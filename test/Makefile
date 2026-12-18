# util - A collection of standalone utilities for C
# Copyright (c) 2025 - 2026 Yixiang Qiu. Released under the MIT License, see LICENSE.

# Invoked from the root Makefile: make test, make test-<module>.
# Runs from test/, so test data paths are relative to it (data/*.ini).

ROOT  := ..
MKDIR := $(ROOT)/mk

include $(MKDIR)/config.mk
include $(MKDIR)/toolchain.mk

BUILDDIR   := $(ROOT)/build/$(OS)
TESTDIR    := $(BUILDDIR)/test
OBJDIR     := $(TESTDIR)/obj
DEPDIR     := $(TESTDIR)/dep
STATIC_LIB := $(BUILDDIR)/lib/lib$(LIB_NAME).a

UNITDIR  := unit
UNIT_BIN := $(TESTDIR)/unit

UNIT_SRCS := $(wildcard $(UNITDIR)/*.c)
UNIT_OBJS := $(patsubst %.c, $(OBJDIR)/%.c.o, $(UNIT_SRCS))
DEPS      := $(patsubst $(OBJDIR)/%.o, $(DEPDIR)/%.d, $(UNIT_OBJS))

-include $(DEPS)

UNIT_CFLAGS  := -std=c11 $(CFLAGS_WARN) $(CFLAGS_OPT) $(CFLAGS_SAN) \
                $(CFLAGS_DEF) -I $(ROOT)/include
UNIT_LDFLAGS := -pthread $(CFLAGS_SAN)

.PHONY: unit unit-build

unit: unit-build
	@$(UNIT_BIN) $(SUITE)

unit-build: $(UNIT_BIN)

$(UNIT_BIN): $(UNIT_OBJS) $(STATIC_LIB)
	@mkdir -p $(dir $@)
	@$(CC) $(UNIT_LDFLAGS) -o $@ $(UNIT_OBJS) $(STATIC_LIB)
	@echo "  LD    $(@:$(ROOT)/%=%)"

$(OBJDIR)/%.c.o: %.c
	@mkdir -p $(dir $@) $(dir $(DEPDIR)/$*.c.d)
	@$(CC) $(UNIT_CFLAGS) -MMD -MP -MF $(DEPDIR)/$*.c.d -MT $@ -c $< -o $@
	@echo "  CC    test/$<"
