#include <stdint.h>
#include <string.h>
#include <stdlib.h>

typedef struct{
	char* info;
	uint32_t len;
	uint32_t capacity;
} dm_str;

static void DMS_realloc(dm_str* target, uint32_t add_bytes)
{
	if(add_bytes==0)
		add_bytes = 256;

	target->info = realloc(target->info, target->capacity + add_bytes);
	target->capacity += add_bytes;
}

static void DMS_add_cstr_after_end(dm_str* target, char* addon)
{
	if(strlen(addon) == 0)
		return;

	if(target->len + strlen(addon) >= target->capacity)
		DMS_realloc( target, strlen(addon) );

	for(int i=0; i<strlen(addon); ++i)
	{
		target->info[target->len+i] = addon[i];
	}

	target->len += strlen(addon);
}

static void DMS_add_cstr_before_begin(dm_str* target, char* addon)
{
	if(strlen(addon) == 0)
		return;

	if(target->len + strlen(addon) >= target->capacity)
		DMS_realloc( target, strlen(addon) );

	for(int i=target->len-1; i>=0; i--)
	{ 
		target->info[i+strlen(addon)] = target->info[i];
	}

	target->len += strlen(addon);

	for(int i=0; i<strlen(addon); i++)
	{
		target->info[i] = addon[i];
	}
}
