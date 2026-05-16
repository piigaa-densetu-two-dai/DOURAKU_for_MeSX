#include <stdio.h>
#include <stdint.h>
#include <string.h>

#include "patch.h"

const uint8_t org[] = {
	0xdd, 0x36, 0x00, 0x22, 0xdd, 0x36, 0x0a, 0x0c, 0xdd, 0x36, 0x0b, 0x00, 0xdd, 0x36, 0x08, 0x00,
	0xdd, 0x36, 0x09, 0x00, 0xdd, 0x36, 0x00, 0x0a, 0xdd, 0x7e, 0x10, 0xfd, 0x77, 0x00, 0xdd, 0x7e,
	0x10, 0xdd, 0x7e, 0x10, 0xfd, 0x77, 0x01, 0xdd, 0x7e, 0x10, 0xdd, 0x7e, 0x10, 0xfd, 0x77, 0x02,
	0xdd, 0x7e, 0x10, 0xdd, 0x7e, 0x10, 0xfd, 0x77, 0x03, 0xdd, 0x7e, 0x10, 0xdd, 0x7e, 0x10, 0xfd,
	0x77, 0x04, 0xdd, 0x7e, 0x10, 0xdd, 0x7e, 0x10, 0xfd, 0x77, 0x05, 0xdd, 0x7e, 0x10, 0xdd, 0x36,
	0x00, 0x22
};

int main(int argc, char *argv[])
{
	FILE *fp;
	uint8_t bios[1024 * 16];
	uint32_t i;

	if (argc != 4) {
		fprintf(stderr, "～ ピーガー伝説のMAC注入器 ～\n");
		fprintf(stderr, "使い方\n");
		fprintf(stderr, "	%s <MACアドレス> <入力BIOSファイル> <出力BIOSファイル>\n", argv[0]);
		fprintf(stderr, "例\n");
		fprintf(stderr, "	%s 00:11:22:33:44:55 bios.rom bios_with_mac.rom\n", argv[0]);
		return 1;
	}

	if (sscanf(argv[1], "%02hhx:%02hhx:%02hhx:%02hhx:%02hhx:%02hhx", &patch[0x03], &patch[0x07], &patch[0x0b], &patch[0x0f], &patch[0x13], &patch[0x17]) != 6) {
		fprintf(stderr, "MACアドレスが不正です\n");
		return 1;
	}
	patch[0x03] &= 0b11111110;
	printf("MACアドレス: %02hhx:%02hhx:%02hhx:%02hhx:%02hhx:%02hhx\n", patch[0x03], patch[0x07], patch[0x0b], patch[0x0f], patch[0x13], patch[0x17]);

	if (!(fp = fopen(argv[2], "rb"))) {
		perror(argv[2]);
		return 1;
	}
	if (fread(bios, 1, sizeof(bios), fp) != sizeof(bios)) {
		fprintf(stderr, "ファイルサイズが不正です\n");
		return 1;
	}
	fclose(fp);

	for (i = 0; i <= (sizeof(bios) - sizeof(org)); i++) {
		if (memcmp(&bios[i], org, sizeof(org)) == 0) {
			printf("注入アドレス: 0x%04x\n", i);
			break;
		}
	}
	if ((sizeof(bios) - sizeof(org)) < i) {
		fprintf(stderr, "注入不可能なファイルです\n");
		return 1;
	}
	memcpy(&bios[i], patch, sizeof(patch));

	if (!(fp = fopen(argv[3], "wb"))) {
		perror(argv[3]);
		return 1;
	}
	if (fwrite(bios, 1, sizeof(bios), fp) != sizeof(bios)) {
		perror(argv[3]);
		return 1;
	}
	fclose(fp);

	fprintf(stderr, "注入完了\n");

	return 0;
}
