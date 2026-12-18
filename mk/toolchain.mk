# util - A collection of standalone utilities for C
# Copyright (c) 2025 - 2026 Yixiang Qiu. Released under the MIT License, see LICENSE.

CC      := cc
AR      := ar
PYTHON  := python3

UNAME_S := $(shell uname -s)
OS      := $(shell uname -s | tr A-Z a-z)
ifeq ($(UNAME_S),Darwin)
    SHLIB_EXT     := dylib
    LDFLAGS_SHLIB := -dynamiclib -install_name @rpath/lib$(LIB_NAME).dylib
else
    SHLIB_EXT     := so
    LDFLAGS_SHLIB := -shared -Wl,-soname,lib$(LIB_NAME).so
endif

CFLAGS_WARN := -Wall -Wextra -Werror -Wshadow

ifeq ($(DEBUG),1)
    CFLAGS_OPT := -O0 -g3
    CFLAGS_SAN := -fsanitize=$(SAN) -fno-omit-frame-pointer
else
    CFLAGS_OPT := -O2
endif

ifneq ($(UNAME_S),Darwin)
    CFLAGS_DEF := -D_POSIX_C_SOURCE=200809L
endif

CFLAGS_INC := -I include

CFLAGS  := -std=c11 -fPIC $(CFLAGS_WARN) $(CFLAGS_OPT) $(CFLAGS_SAN) \
           $(CFLAGS_DEF) $(CFLAGS_INC)

LDFLAGS := $(CFLAGS_SAN)

ARFLAGS := rcs
