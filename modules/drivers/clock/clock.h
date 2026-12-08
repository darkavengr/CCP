#include <stdint.h>

#define CMOS_TIMEDATE_SIZE 6

#define CMOS_COMMAND_PORT	0x70
#define CMOS_DATA_PORT		0x71

#define CMOS_SECONDS	0
#define CMOS_MINUTES	2
#define CMOS_HOURS	4
#define CMOS_DAY	7
#define CMOS_MONTH	8
#define CMOS_CENTURY	32
#define CMOS_YEAR	9

size_t clock_init(char *init);
size_t clockio_read(TIME *buf,size_t ignored);
size_t clockio_write(TIME *buf,size_t ignored);

