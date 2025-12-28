#ifndef LPC2129_H
#define LPC2129_H

/* Registers for LPC2129 */
typedef volatile unsigned int reg32;

/* General Purpose Input/Output (GPIO) */
#define IOPIN0    (*((reg32 *) 0xE0028000))
#define IOSET0    (*((reg32 *) 0xE0028004))
#define IODIR0    (*((reg32 *) 0xE0028008))
#define IOCLR0    (*((reg32 *) 0xE002800C))

#define IOPIN1    (*((reg32 *) 0xE0028010))
#define IOSET1    (*((reg32 *) 0xE0028014))
#define IODIR1    (*((reg32 *) 0xE0028018))
#define IOCLR1    (*((reg32 *) 0xE002801C))

/* Pin Connect Block */
#define PINSEL0   (*((reg32 *) 0xE002C000))
#define PINSEL1   (*((reg32 *) 0xE002C004))
#define PINSEL2   (*((reg32 *) 0xE002C014))

/* PLL */
#define PLLCON    (*((reg32 *) 0xE0029080))
#define PLLCFG    (*((reg32 *) 0xE0029084))
#define PLLSTAT   (*((reg32 *) 0xE0029088))
#define PLLFEED   (*((reg32 *) 0xE002908C))

/* VPB Divider */
#define VPBDIV    (*((reg32 *) 0xE01FC100))

#endif // LPC2129_H
