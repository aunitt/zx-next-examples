ZCC ?= zcc
# Keep the flags when a caller overrides the compiler command.
# -Cs passes --Werror to ZSDCC, making C warnings fail the build.
ZCCFLAGS = +zxn -clib=sdcc_iy -Cs--Werror -m
