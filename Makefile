WANGC ?= wangc
SDL_CFLAGS := $(shell pkg-config --cflags sdl2 2>/dev/null || echo -I/opt/homebrew/include)
SDL_LIBS   := $(shell pkg-config --libs sdl2 2>/dev/null || echo -L/opt/homebrew/lib -lSDL2)

.PHONY: all build test clean

all: build

build:
	$(WANGC) emit-c examples/hello.wg > /tmp/wgpu_hello.c
	cc -O2 /tmp/wgpu_hello.c src/wgpu_sdl.c $(SDL_CFLAGS) $(SDL_LIBS) -o wgpu-demo
	strip wgpu-demo
	rm -f /tmp/wgpu_hello.c

test: build
	test -x ./wgpu-demo
	@echo "PASS: wgpu-demo built successfully"

clean:
	rm -f wgpu-demo /tmp/wgpu_hello.c
