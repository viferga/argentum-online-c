////////////////////////////////////////////////////////////
// Headers
////////////////////////////////////////////////////////////
#include <stdio.h>

int main(int argc, char *argv[]) {
	FILE * file;
	unsigned int size = 1024;
	unsigned int width = 4;
	unsigned int height = 4;
	unsigned int buffer[] = { 0,  1,  2,  3,
							  4,  5,  6,  7,
							  8,  9,  10, 11,
							  12, 13, 14, 15 };

	file = fopen("terrain_index.raw", "wb+");
	
	if (file) {
		fwrite(&size, sizeof(unsigned int), 1, file);
		fwrite(&width, sizeof(unsigned int), 1, file);
		fwrite(&height, sizeof(unsigned int), 1, file);
		fwrite(buffer, sizeof(unsigned int), width * height, file);
		fclose(file);
	}

	return 0;
}