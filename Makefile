# Makefile for the Final Project. Keep it in your project folder.
#
# 1. After SRCS, list every .c file of your program; after HDRS, every .h file.
#    Do not list checker.c: it is the test checker, not part of your program.
# 2. Build by running this command in your project folder:
#        make             (macOS / Linux)
#        mingw32-make     (Windows)
#    It creates the program "inventory" (inventory.exe on Windows).
#
# Do not change CC, CFLAGS or the command line below: the TA team builds
# every project on Linux with exactly this command.
# The command line under "inventory:" must start with a TAB, not with spaces.

CC     = gcc
CFLAGS = -std=c11 -Wall -Wextra
SRCS   = main.c store.c price.c import.c query.c report.c cart.c cart_cmd.c stock.c checkout.c promo.c pricing.c gift.c save.c load.c util.c
HDRS   = store.h commands.h cart.h pricing.h gift.h util.h 

inventory: $(SRCS) $(HDRS)
	$(CC) $(CFLAGS) $(SRCS) -o inventory -lm
