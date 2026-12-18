# util - A collection of standalone utilities for C
# Copyright (c) 2026 Yixiang Qiu. Released under the MIT License, see LICENSE.

MKDIR := mk

include $(MKDIR)/config.mk
include $(MKDIR)/toolchain.mk

BUILDDIR := build/$(OS)
DEPDIR   := $(BUILDDIR)/dep
OBJDIR   := $(BUILDDIR)/obj
LIBDIR   := $(BUILDDIR)/lib
SRCDIR   := src
INCDIR   := include

SRCS := $(wildcard $(SRCDIR)/*.c)
OBJS := $(patsubst %.c, $(OBJDIR)/%.c.o, $(SRCS))
DEPS := $(patsubst $(OBJDIR)/%.o, $(DEPDIR)/%.d, $(OBJS))

-include $(DEPS)

STATIC_LIB := $(LIBDIR)/lib$(LIB_NAME).a
SHARED_LIB := $(LIBDIR)/lib$(LIB_NAME).$(SHLIB_EXT)

$(OBJDIR)/%.c.o: %.c
	@mkdir -p $(dir $@) $(dir $(DEPDIR)/$*.c.d)
	@$(CC) $(CFLAGS) -MMD -MP -MF $(DEPDIR)/$*.c.d -MT $@ -c $< -o $@
	@echo "  CC    $<"

.PHONY: all static shared test clang format doc doc-html docker docker-image clean version help
.DEFAULT_GOAL := help

all: static shared

$(STATIC_LIB): $(OBJS)
	@mkdir -p $(LIBDIR)
	@rm -f $@
	@$(AR) $(ARFLAGS) $@ $(OBJS)
	@echo "  AR    $@"

$(SHARED_LIB): $(OBJS)
	@mkdir -p $(LIBDIR)
	@$(CC) $(LDFLAGS_SHLIB) $(LDFLAGS) -o $@ $(OBJS)
	@echo "  LD    $@"

static: $(STATIC_LIB)

shared: $(SHARED_LIB)

test: static
	@$(MAKE) --no-print-directory -C test unit

test-%: static
	@$(MAKE) --no-print-directory -C test unit SUITE=$*

clang:
	@$(MAKE) clean
	@bear -- $(MAKE) test

format:
	@find $(INCDIR) $(SRCDIR) test -name "*.[ch]" -exec clang-format -i {} +
	@echo "  FMT   $(INCDIR) $(SRCDIR) test"

docker-image:
	@docker build -t $(DOCKER_IMAGE) - < Dockerfile

docker: docker-image
	@docker run --rm -it \
		--hostname $(DOCKER_IMAGE) \
		--cap-add=SYS_PTRACE --security-opt seccomp=unconfined \
		-v "$(CURDIR)":/$(DOCKER_IMAGE) -w /$(DOCKER_IMAGE) $(DOCKER_IMAGE)

DOCDIR  := docs
DOCOUT  := build/docs
DOCVENV := .venv
DOCPORT ?= 8000

$(DOCVENV)/.stamp: $(DOCDIR)/requirements.txt
	@$(PYTHON) -m venv $(DOCVENV)
	@$(DOCVENV)/bin/pip install -q --disable-pip-version-check -r $<
	@touch $@

doc-html: $(DOCVENV)/.stamp
	@$(DOCVENV)/bin/mkdocs build -q -f $(DOCDIR)/mkdocs.yml -d $(CURDIR)/$(DOCOUT)
	@echo "  DOC   $(DOCOUT)/index.html"

doc: $(DOCVENV)/.stamp
	@$(DOCVENV)/bin/mkdocs serve -f $(DOCDIR)/mkdocs.yml -a localhost:$(DOCPORT)

# @private
deploy: $(DOCVENV)/.stamp
	@$(DOCVENV)/bin/mkdocs gh-deploy -f $(DOCDIR)/mkdocs.yml

clean:
	@rm -rf build

version:
	@echo "$(LIB_NAME) v$(VERSION_MAJOR).$(VERSION_MINOR).$(VERSION_PATCH)"

help:
	@echo "$(LIB_NAME) - A collection of standalone utilities for C v$(VERSION_MAJOR).$(VERSION_MINOR).$(VERSION_PATCH)"
	@echo "Copyright (c) 2026 Yixiang Qiu. Released under the MIT License."
	@echo ""
	@echo "USAGE:"
	@echo "    make all                 - build static and shared libraries"
	@echo "    make static              - build lib$(LIB_NAME).a"
	@echo "    make shared              - build lib$(LIB_NAME).$(SHLIB_EXT)"
	@echo "    make DEBUG=0 <target>    - build with -O2 and no sanitizers"
	@echo "    make test                - build and run all unit tests"
	@echo "    make test-<module>       - run one module's unit tests (e.g. make test-argparse)"
	@echo "    make docker              - build image and open a shell with the repo mounted"
	@echo "    make doc                 - build docs and serve them at localhost:$(DOCPORT)"
	@echo "    make doc-html            - build docs into $(DOCOUT)"
	@echo ""
	@echo "    make clean               - clean the build directory"
	@echo "    make help                - show this help message"
	@echo "    make clang               - generate compile_commands.json"
	@echo "    make format              - run clang-format over include, src and test"
	@echo "    make version             - show the version of the library"
	@echo ""
