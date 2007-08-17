/*
 *  PS3 flash memory os area.
 *
 *  Copyright (C) 2006 Sony Computer Entertainment Inc.
 *  Copyright 2006 Sony Corp.
 *
 *  This library is free software; you can redistribute it and/or
 *  modify it under the terms of the GNU Library General Public
 *  License as published by the Free Software Foundation;
 *  version 2 of the License.
 *
 *  This library is distributed in the hope that it will be useful,
 *  but WITHOUT ANY WARRANTY; without even the implied warranty of
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 *  Library General Public License for more details.
 *
 *  You should have received a copy of the GNU Library General Public
 *  License along with this library; if not, write to the Free Software
 *  Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA  02111-1307 USA
 */

#include <string.h>
#include "ps3-flash.h"

#if defined(DEBUG)
#define DBG(_args...) do {printf(_args);} while(0)
#else
static inline int __attribute__ ((format (printf, 1, 2)))
	DBG(const char *fmt, ...) {return 0;}
#endif

static unsigned int align_up(unsigned int val, unsigned int size)
{
	return (val + (size - 1)) & (~(size - 1));
}

static struct os_area_db_id *db_index_64(
	const union os_area_db *db)
{
	return (void*)(db->raw + db->header.index_64);
}

static uint64_t *db_values_64(const union os_area_db *db)
{
	return (void*)(db->raw + db->header.index_64
		+ align_up(db->header.count_64, 8));
}

static struct os_area_db_id *db_index_32(
	const union os_area_db *db)
{
	return (void*)(db->raw + db->header.index_32);
}

static uint32_t *db_values_32(const union os_area_db *db)
{
	return (void*)(db->raw + db->header.index_32 + db->header.count_32);
}

static struct os_area_db_id *db_index_16(
	const union os_area_db *db)
{
	return (void*)(db->raw + db->header.index_16);
}

static uint16_t *db_values_16(const union os_area_db *db)
{
	return (void*)(db->raw + db->header.index_16 + db->header.count_16);
}

static uint64_t *dig_for_64(union os_area_db *db,
	const struct os_area_db_id *id, int delete)
{
	struct os_area_db_id *i;
	const struct os_area_db_id *end;
	uint64_t *d;

	for (i = db_index_64(db),
		end = db_index_64(db) + db->header.count_64,
		d = db_values_64(db); i < end; i++, d++) {

		if (id->owner && id->owner != i->owner)
			continue;

		if (id->key && id->key != i->key)
			continue;

		DBG("%s:%d: %s (%u:%u) = %llxh\n", __func__, __LINE__,
			(delete ? "deleted" : "found"), i->owner, i->key,
			(unsigned long long)*d);
			
		if (delete) {
			i->owner = 0;
			i->key = 0;
			*d = 0;
		}
		return d;
	}
	DBG("%s:%d: (%u:%u): not found\n", __func__, __LINE__, id->owner,
		id->key);
	return NULL;
}

static uint64_t *find_64(union os_area_db *db,
	const struct os_area_db_id *id)
{
	return dig_for_64(db, id, 0);
}
static int delete_64(union os_area_db *db,
	const struct os_area_db_id *id)
{
	return (dig_for_64(db, id, 1) != NULL);
}

static uint32_t *dig_for_32(union os_area_db *db,
	const struct os_area_db_id *id, int delete)
{
	struct os_area_db_id *i;
	const struct os_area_db_id *end;
	uint32_t *d;

	for (i = db_index_32(db),
		end = db_index_32(db) + db->header.count_32,
		d = db_values_32(db); i < end; i++, d++) {

		if (id->owner && id->owner != i->owner)
			continue;

		if (id->key && id->key != i->key)
			continue;

		DBG("%s:%d: %s (%u:%u) = %llxh\n", __func__, __LINE__,
			(delete ? "deleted" : "found"), i->owner, i->key,
			(unsigned long long)*d);
			
		if (delete) {
			i->owner = 0;
			i->key = 0;
			*d = 0;
		}
		return d;
	}
	DBG("%s:%d: (%u:%u): not found\n", __func__, __LINE__, id->owner,
		id->key);
	return NULL;
}

static uint32_t *find_32(union os_area_db *db,
	const struct os_area_db_id *id)
{
	return dig_for_32(db, id, 0);
}
static int delete_32(union os_area_db *db,
	const struct os_area_db_id *id)
{
	return (dig_for_32(db, id, 1) != NULL);
}

static uint16_t *dig_for_16(union os_area_db *db,
	const struct os_area_db_id *id, int delete)
{
	struct os_area_db_id *i;
	const struct os_area_db_id *end;
	uint16_t *d;

	if (!db->header.count_16)
		return NULL;

	for (i = db_index_16(db),
		end = db_index_16(db) + db->header.count_16,
		d = db_values_16(db); i < end; i++, d++) {

		if (id->owner && id->owner != i->owner)
			continue;

		if (id->key && id->key != i->key)
			continue;

		DBG("%s:%d: %s (%u:%u) = %llxh\n", __func__, __LINE__,
			(delete ? "deleted" : "found"), i->owner, i->key,
			(unsigned long long)*d);
			
		if (delete) {
			i->owner = 0;
			i->key = 0;
			*d = 0;
		}
		return d;
	}
	DBG("%s:%d: (%u:%u): not found\n", __func__, __LINE__, id->owner,
		id->key);
	return NULL;
}

static uint16_t *find_16(union os_area_db *db,
	const struct os_area_db_id *id)
{
	return dig_for_16(db, id, 0);
}

static int delete_16(union os_area_db *db,
	const struct os_area_db_id *id)
{
	return (dig_for_16(db, id, 1) != NULL);
}

/**
 * os_area_db_read - Read the os area database.
 */

int os_area_db_read(union os_area_db *db, const struct os_area_header *h,
	FILE *dev)
{
	int result;
	size_t bytes;

	if (!dev) {
		DBG("%s:%d: bad stream\n", __func__, __LINE__);
		return -1;
	}

	result = os_area_header_verify(h);

	if (result) {
		DBG("%s:%d: invalid os_area_header\n", __func__, __LINE__);
		return -1;
	}

	/* other_os */

	result = fseek(dev, h->other_os_data_offset
		* OS_AREA_SEGMENT_SIZE, SEEK_SET);

	if (result) {
		fprintf(stderr, "%s:%d: seek error: os_area_other_os.\n",
			__func__, __LINE__);
		perror(0);
		return result;
	}

	bytes = fread(db, 1, sizeof(union os_area_db), dev);

	if (bytes < sizeof(union os_area_db)) {
		fprintf(stderr, "%s:%d: read error: os_area_other_os.\n",
			__func__, __LINE__);
		perror(0);
		return -1;
	}

	result = os_area_db_verify(db);

	if (result) {
		fprintf(stderr, "%s:%d: invalid db header\n",
			__func__, __LINE__);
		return -1;
	}

	return 0;
}

int os_area_db_write(const union os_area_db *db, const struct os_area_header *h,
	FILE *dev)
{
	int result;
	size_t bytes;

	if (!dev) {
		DBG("%s:%d: bad stream\n", __func__, __LINE__);
		return -1;
	}

	result = os_area_header_verify(h);

	if (result) {
		fprintf(stderr, "%s:%d: invalid os_area_header\n",
			__func__, __LINE__);
		return -1;
	}

	if (!h->other_os_data_offset) {
		DBG("%s:%d: bad other_os_data_offset\n", __func__, __LINE__);
		return -1;
	}

	result = fseek(dev, h->other_os_data_offset
		* OS_AREA_SEGMENT_SIZE, SEEK_SET);

	if (result) {
		fprintf(stderr, "%s:%d: seek error: os_area_other_os.\n",
			__func__, __LINE__);
		perror(0);
		return result;
	}

	bytes = fwrite(db, 1, sizeof(union os_area_db), dev);

	if (bytes < sizeof(union os_area_db)) {
		fprintf(stderr, "%s:%d: fwrite error: os_area_other_os.\n",
			__func__, __LINE__);
		perror(0);
		return -1;
	}

	return 0;
}

void os_area_db_init(union os_area_db *db)
{
	/*
	 * item     | start | size
	 * ---------+-------+-------
	 * head     | 0     | 24
	 * index_64 | 24    | 32
	 * data_64  | 56    | 28*8 = 224
	 * index_32 | 280   | 32
	 * data_32  | 312   | 28*4 = 112
	 * index_16 | 424   | 32
	 * data_16  | 456   | 28*2 = 56
	 * end      | 512   | -
	 */

	memset(db, 0, sizeof(union os_area_db));

	db->header.magic_num = 0x2d64622dU;
	//db->header.magic_num = 11111111111; // for debug!!!!
	db->header.version = 1;
	db->header.index_64 = sizeof(db->header);
	db->header.count_64 = 28;
	db->header.index_32 = db->header.index_64 + 32
		+ 8 * db->header.count_64;
	db->header.count_32 = 28;
	db->header.index_16 = db->header.index_32 + 32
		+ 4 * db->header.count_32;
	db->header.count_16 = 28;
}

int os_area_db_verify(const union os_area_db *db)
{
	//printf("%s:%d %p\n", __func__, __LINE__, db);

	if (db->header.magic_num != 0x2d64622dU) {
		fprintf(stderr, "%s:%d magic_num failed\n", __func__, __LINE__);
		return -1;
	}

	if (db->header.version != 1) {
		fprintf(stderr, "%s:%d version failed\n", __func__, __LINE__);
		return -1;
	}

	return 0;
}

int os_area_db_get(union os_area_db *db,
	const struct os_area_db_id *id, uint64_t *value)
{
	return -1;
}

int os_area_db_remove(union os_area_db *db,
	const struct os_area_db_id *id)
{
	if (delete_16(db, id))
		return 0;
	else if (delete_32(db, id))
		return 0;
	return !delete_64(db, id);
}

int os_area_db_set_64(union os_area_db *db,
		const struct os_area_db_id *id, uint64_t value)
{
	struct os_area_db_id *i;
	const struct os_area_db_id *end;
	uint64_t *d;

	DBG("%s:%d: (%u:%u) = %llxh\n", __func__, __LINE__,
		id->owner, id->key, (unsigned long long)value);

	os_area_db_remove(db, id);

	for (i = db_index_64(db),
		end = db_index_64(db) + db->header.count_64,
		d = db_values_64(db); i < end; i++, d++) {

		DBG("%s:%d: found (%u:%u)\n", __func__, __LINE__, i->owner,
			i->key);

		if (i->key == 0 && i->owner == 0) {
			*i = *id;
			*d = value;
			DBG("%s:%d: wrote [%u] (%u:%u) = %llxh\n",
				__func__, __LINE__,
				(unsigned int)(i - db_index_64(db)),
				id->owner, id->key, (unsigned long long)value);
			return 0;
		}
	}

	DBG("%s:%d: (%u:%u): db full\n", __func__, __LINE__, id->owner,
		id->key);
	return -1;
}

int os_area_db_set_32(union os_area_db *db,
		const struct os_area_db_id *id, uint32_t value)
{
	struct os_area_db_id *i;
	const struct os_area_db_id *end;
	uint32_t *d;

	DBG("%s:%d: (%u:%u) = %llxh\n", __func__, __LINE__,
		id->owner, id->key, (unsigned long long)value);

	os_area_db_remove(db, id);

	for (i = db_index_32(db),
		end = db_index_32(db) + db->header.count_32,
		d = db_values_32(db); i < end; i++, d++) {

		DBG("%s:%d: found (%u:%u)\n", __func__, __LINE__, i->owner,
			i->key);

		if (i->key == 0 && i->owner == 0) {
			*i = *id;
			*d = value;
			DBG("%s:%d: wrote [%u] (%u:%u) = %llxh\n",
				__func__, __LINE__,
				(unsigned int)(i - db_index_32(db)),
				id->owner, id->key, (unsigned long long)value);
			return 0;
		}
	}

	DBG("%s:%d: (%u:%u): db full\n", __func__, __LINE__, id->owner,
		id->key);
	return -1;
}

int os_area_db_set_16(union os_area_db *db,
		const struct os_area_db_id *id, uint16_t value)
{
	struct os_area_db_id *i;
	const struct os_area_db_id *end;
	uint16_t *d;

	DBG("%s:%d: (%u:%u) = %llxh\n", __func__, __LINE__,
		id->owner, id->key, (unsigned long long)value);

	os_area_db_remove(db, id);

	for (i = db_index_16(db),
		end = db_index_16(db) + db->header.count_16,
		d = db_values_16(db); i < end; i++, d++) {

		DBG("%s:%d: found (%u:%u)\n", __func__, __LINE__, i->owner,
			i->key);

		if (i->key == 0 && i->owner == 0) {
			*i = *id;
			*d = value;
			DBG("%s:%d: 16[%u] wrote (%u:%u) = %llxh\n",
				__func__, __LINE__,
				(unsigned int)(i - db_index_16(db)),
				id->owner, id->key, (unsigned long long)value);
			return 0;
		}
	}

	DBG("%s:%d: (%u:%u): db full\n", __func__, __LINE__, id->owner,
		id->key);
	return -1;
}

void os_area_db_print(const union os_area_db *db,
	const struct os_area_db_id *const id)
{
	unsigned int c;
	const struct os_area_db_id *i;
	const uint64_t *data_64;
	const uint32_t *data_32;
	const uint16_t *data_16;
	char s[9];

	/* 64 bit */

	for (c = 0, i = db_index_64(db), data_64 = db_values_64(db);
		c < db->header.count_64; c++, i++, data_64++) {
		const char *p = (const char *)data_64;

		if (id->owner && id->owner != i->owner)
			continue;

		if (id->key && id->key != i->key)
			continue;

		s[0] = (p[0] < 127 && p[0] > 31) ? p[0] : '.';
		s[1] = (p[1] < 127 && p[1] > 31) ? p[1] : '.';
		s[2] = (p[2] < 127 && p[2] > 31) ? p[2] : '.';
		s[3] = (p[3] < 127 && p[3] > 31) ? p[3] : '.';
		s[4] = (p[4] < 127 && p[4] > 31) ? p[4] : '.';
		s[5] = (p[5] < 127 && p[5] > 31) ? p[5] : '.';
		s[6] = (p[6] < 127 && p[6] > 31) ? p[6] : '.';
		s[7] = (p[7] < 127 && p[7] > 31) ? p[7] : '.';
		s[8] = 0;

		printf("  64[%2u] (%u:%u): %llxh(%llu) - %s\n", c,
			i->owner, i->key,
			(unsigned long long)*data_64,
			(unsigned long long)*data_64, s);
		//printf("  id      %p\n", i);
		//printf("  data_64 %p\n", data_64);
	}

	/* 32 bit */

	for (c = 0, i = db_index_32(db), data_32 = db_values_32(db);
		c < db->header.count_32; c++, i++, data_32++) {
		const char *p = (const char *)data_32;

		if (id->owner && id->owner != i->owner)
			continue;

		if (id->key && id->key != i->key)
			continue;

		s[0] = (p[0] < 127 && p[0] > 31) ? p[0] : '.';
		s[1] = (p[1] < 127 && p[1] > 31) ? p[1] : '.';
		s[2] = (p[2] < 127 && p[2] > 31) ? p[2] : '.';
		s[3] = (p[3] < 127 && p[3] > 31) ? p[3] : '.';
		s[4] = 0;

		printf("  32[%2u] (%u:%u): %lxh(%lu) - %s\n", c,
			i->owner, i->key, (unsigned long)*data_32,
			(unsigned long)*data_32, s);
		//printf("  id      %p\n", id);
		//printf("  data_32 %p\n", data_32);
	}

	/* 16 bit */

	for (c = 0, i = db_index_16(db), data_16 = db_values_16(db);
		c < db->header.count_16; c++, i++, data_16++) {
		const char *p = (const char *)data_16;

		if (id->owner && id->owner != i->owner)
			continue;

		if (id->key && id->key != i->key)
			continue;

		s[0] = (p[0] < 127 && p[0] > 31) ? p[0] : '.';
		s[1] = (p[1] < 127 && p[1] > 31) ? p[1] : '.';
		s[2] = 0;

		printf("  16[%2u] (%u:%u): %xh(%u) - %s\n",
			c, i->owner, i->key, (unsigned int)*data_16,
			(unsigned int)*data_16, s);
		//printf("  id      %p\n", id);
		//printf("  data_16 %p\n", data_16);
	}
}

int os_area_db_format(union os_area_db *db, const struct os_area_header *h,
	FILE *dev)
{
	int result;

	os_area_db_init(db);
	os_area_db_write(db, h, dev);
	result = os_area_db_read(db, h, dev);

	if (result)
		fprintf(stderr, "%s:%d: db_format failed.\n", __func__,
		__LINE__);

	return result;
}

int os_area_db_get_rtc_diff(const union os_area_db *db,
	uint64_t *rtc_diff)
{
	return -1;
}

int os_area_db_get_video_mode(const union os_area_db *db,
	unsigned int *video_mode)
{
	return -1;
}

const char *os_area_db_list_owners(void)
{
	return
	"Known database owners:\n"
	"  owner: LINUX:       1\n"
	"  owner: PETITBOOT:   2\n"
	"  owner: PROTOTYPE:   31\n"
	"Known database keys:\n"
	"  key: NONE:          0\n"
	"  key: LDR_CHECK_SUM: 1\n"
	"  key: RTC_DIFF:      2\n"
	"  key: VIDEO_MODE:    3\n";
}

void os_area_db_dump_header(const union os_area_db *db, const char *func,
	int line)
{
	printf("%s:%d: db.magic_num:      '%s'\n", func, line,
		(const char*)&db->header.magic_num);
	printf("%s:%d: db.version:         %u\n", func, line,
		db->header.version);
	printf("%s:%d: db.index_64:        %u\n", func, line,
		db->header.index_64);
	printf("%s:%d: db.count_64:        %u\n", func, line,
		db->header.count_64);
	printf("%s:%d: db.index_32:        %u\n", func, line,
		db->header.index_32);
	printf("%s:%d: db.count_32:        %u\n", func, line,
		db->header.count_32);
	printf("%s:%d: db.index_16:        %u\n", func, line,
		db->header.index_16);
	printf("%s:%d: db.count_16:        %u\n", func, line,
		db->header.count_16);
}

