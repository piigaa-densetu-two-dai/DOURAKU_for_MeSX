CC=i686-w64-mingw32-gcc -O2 -fexec-charset=cp932 -Wall

.SUFFIXES: .asm .rom

all: injector

injector: injector.c patch.h
	$(CC) -o $@ $<
	strip $@

.asm.rom:
	zasm --z80 -l0 -i $< -o $@

.rom.h:
	xxd -i $< | sed "s/unsigned char/uint8_t/;s/patch_rom/patch/;/unsigned int/d" > $@

clean:
	$(RM) injector patch.h patch.rom
