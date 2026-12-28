ZCC ?= zcc
# Keep flags separate from ZCC so the CI Docker command uses them too.
# -Cs passes --Werror to ZSDCC, making C warnings fail the build.
ZCCFLAGS = +zxn -clib=sdcc_iy -Cs--Werror -m
