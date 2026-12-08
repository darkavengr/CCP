/*  CCP Version 0.0.1
	   (C) Matthew Boote 2020-2023
7
	   This file is part of CCP.

	   CCP is free software: you can redistribute it and/or modify
	   it under the terms of the GNU General Public License as published by
	   the Free Software Foundation, either version 3 of the License, or
	   (at your option) any later version.

	   CCP is distributed in the hope that it will be useful,
	   but WITHOUT ANY WARRANTY; without even the implied warranty of
	   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
	   GNU General Public License for more details.

	   You should have received a copy of the GNU General Public License
	   along with CCP.  If not, see <https://www.gnu.org/licenses/>.
*/

#include <stdint.h>
#include "errors.h"
#include "mutex.h"
#include "device.h"
#include "vfs.h"
#include "clock.h"
#include "debug.h"
#include "string.h"
#include "time.h"

#define MODULE_INIT clock_init

/*
 * Initialize RTC
 *
 * In:  init	Initialization string
 *
 * Returns: nothing
 *
 */

size_t clock_init(char *init) {
CHARACTERDEVICE device;

strncpy(&device.name,"CLOCK$",MAX_PATH);
device.charioread=&clockio_read;
device.chariowrite=&clockio_write;
device.ioctl=NULL;
device.flags=0;
device.data=NULL;
device.next=NULL;

if(add_character_device(&device) == -1) { 	/* add character device */
	kprintf_direct("clock: Can't register character device %s: %s\n",device.name,kstrerr(getlasterror()));
	return(-1);
}

setlasterror(NO_ERROR);
return(NO_ERROR);
}

/*
 * Read RTC
 *
 * In:  buf	Buffer
	ignored	This parameter is ignored
 *
 *  Returns: 0 on success or -1 on failure
 *
 */
size_t clockio_read(TIME *buf,size_t ignored) {
uint8_t temp;

/* get time */
outb(CMOS_COMMAND_PORT,CMOS_HOURS);	/* get hours */
buf->hours=inb(CMOS_DATA_PORT);

outb(CMOS_COMMAND_PORT,CMOS_MINUTES);	/* get minutes */
buf->minutes=inb(CMOS_DATA_PORT);

outb(CMOS_COMMAND_PORT,CMOS_SECONDS);	/* get seconds */
buf->seconds=inb(CMOS_DATA_PORT);

/* get TIME */
outb(CMOS_COMMAND_PORT,CMOS_DAY);	/* get day */
buf->day=inb(CMOS_DATA_PORT);

outb(CMOS_COMMAND_PORT,CMOS_MONTH);	/* get month */
buf->month=inb(CMOS_DATA_PORT);

outb(CMOS_COMMAND_PORT,CMOS_CENTURY);	/* get century */
buf->year=inb(CMOS_DATA_PORT) << 8;

outb(CMOS_COMMAND_PORT,CMOS_YEAR);	/* get year */
temp=inb(CMOS_DATA_PORT);

buf->year |= temp;
return(0);
}

/*
 * Write RTC
 *
 * In:  buf	Buffer
	ignored	This parameter is ignored
 *
 *  Returns: 0 on success or -1 on failure
 *
 */
size_t clockio_write(TIME *buf,size_t ignored) {
/* set time */
outb(CMOS_COMMAND_PORT,CMOS_HOURS);	/* set hours */
outb(CMOS_DATA_PORT,buf->hours);

outb(CMOS_COMMAND_PORT,CMOS_MINUTES);	/* set minutes */
outb(CMOS_DATA_PORT,buf->minutes);

outb(CMOS_COMMAND_PORT,CMOS_SECONDS);	/* set seconds */
outb(CMOS_DATA_PORT,buf->seconds);

/* set TIME */
outb(CMOS_COMMAND_PORT,CMOS_DAY);	/* set day */
outb(CMOS_DATA_PORT,buf->day);

outb(CMOS_COMMAND_PORT,CMOS_MONTH);	/* set month */
outb(CMOS_DATA_PORT,buf->month);

outb(CMOS_COMMAND_PORT,CMOS_CENTURY);	/* set century */
outb(CMOS_DATA_PORT,buf->year >> 8);

outb(CMOS_COMMAND_PORT,CMOS_YEAR);	/* set year */
outb(CMOS_DATA_PORT,buf->year & 0xff);


return(0);
}
