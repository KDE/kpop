#! /bin/sh

# SPDX-FileCopyrightText: none
# SPDX-License-Identifier: CC0-1.0

$XGETTEXT `find . -name "*.cpp" -o -name "*.h"` -o $podir/libkpop6.pot
