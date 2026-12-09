#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>

#define ID3_HEADER_BYTES 10
#define ID3_FRAME_HEADER_BYTES 10

const char* input_filename = NULL;
FILE* input_file = NULL;

uint32_t syncint_decode_32(uint32_t value);
uint8_t get_byte_4meta();
void jump_bytes_4meta(uint32_t now_byte, long after_bytes, uint32_t max);

int main(int argc, char* argv[])
{
	if(argc <= 1)
	{
		fprintf(stderr, "ERROR: no arguments.\n");
		return -1;
	}

	input_file = fopen(argv[1], "rb");
	if(!input_file)
	{
		fprintf(stderr, "ERROR: %s failed to open.\n", argv[1]);
		return -1;
	}
	input_filename = argv[1];

	char identifier[3] = {};
	for(int i=0; i<3; i++)
	{
		identifier[i] = (char)get_byte_4meta();
	}

	if(identifier[0]=='I'
	&& identifier[1]=='D'
	&& identifier[2]=='3')
	{
		uint8_t id3_version_major = get_byte_4meta();
		printf("id3_version_major: %hd\n", id3_version_major);

		for(int i = 0; i < 2; i++)
		{
			get_byte_4meta();
			/* ignoring 2 bytes:
			 * id3_version(_revision)
			 * id3_flags
			 */
		}

		uint32_t id3_size=0;
		for(int i = 0; i < 4; i++)
		{
			id3_size+=(uint32_t)get_byte_4meta() << ( 32 - 8*(i+1) );
		}
		id3_size = syncint_decode_32(id3_size);

		printf("id3_size(total): %u\n", id3_size);


		uint32_t now_bytes = ID3_HEADER_BYTES;
		while(now_bytes < id3_size)
		{
			char frame_id[4] = {};
			for(int i = 0; i < 4; i++)
			{
				frame_id[i] = (char)get_byte_4meta();
			}
			
			if(!frame_id[0])
				break; /* empty data before last frame is acceptable */

			printf("frame_id: %c%c%c%c\n",
				frame_id[0],
				frame_id[1],
				frame_id[2],
				frame_id[3]);

			uint32_t frame_size=0;

			for(int i=0; i<4; i++)
			{
				frame_size += (uint32_t)get_byte_4meta() << ( 32 - 8*(i+1) );
			}
			if(id3_version_major >= 0x04u)
				frame_size = syncint_decode_32(frame_size);

			printf("frame_size: %u\n", frame_size);

			jump_bytes_4meta(now_bytes + ID3_FRAME_HEADER_BYTES - 2,
					2 + (long)frame_size,
					id3_size);
			/* jumped:
			 * frame_flags[2]
			 * frame content
			 */

			now_bytes += ID3_FRAME_HEADER_BYTES + frame_size;

		}

	}
	else
	{
		fprintf(stderr, "ERROR: %s doesn't use ID3 metadata syntax.\n", argv[1]);
		return -1;
	}

	fclose(input_file);

	return 0;
}

uint32_t syncint_decode_32(uint32_t value)
{
    uint32_t a, b, c, d, result = 0x0;
    a = value & 0xFF;
    b = (value >> 8) & 0xFF;
    c = (value >> 16) & 0xFF;
    d = (value >> 24) & 0xFF;

    result = result | a;
    result = result | (b << 7);
    result = result | (c << 14);
    result = result | (d << 21);

    return result;
}

uint8_t get_byte_4meta()
{
	int tmp = fgetc(input_file);
	if(tmp==EOF)
	{
		fprintf(stderr, "ERROR: %s doesn't have a property metadata syntax.\n", input_filename);
		exit(-1);
	}
	return (uint8_t)tmp;
}

void jump_bytes_4meta(uint32_t now_bytes, long after_bytes, uint32_t max)
{
	if( now_bytes+after_bytes>max || fseek(input_file, after_bytes, SEEK_CUR) != 0)
	{
		fprintf(stderr, "ERROR: %s jump meta content failed, maybe content truncated.\n", input_filename);
		exit(-1);
	}
}
