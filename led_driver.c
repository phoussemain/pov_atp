#define F_CPU 13000000UL  

#include <avr/io.h>
#include <util/delay.h>

/* Pin mapping — adjust to your wiring */
#define LE_PORT  PORTC
#define LE_DDR   DDRC
#define LE_BIT   PC2      /* -> MBI5024 LE  */

#define OE_PORT  PORTC
#define OE_DDR   DDRC
#define OE_BIT   PC1      /* -> MBI5024 OE, active low */

static uint16_t led_pattern;   /* bit n = OUT n of the MBI5024 */

static void spi_init(void)
{
    /* SCK and MOSI as outputs; SS (PB2) as output too if unused,
       so it cannot accidentally fall low and drop SPI out of master mode */
    DDRB  |= (1<<PB5) | (1<<PB3) | (1<<PB2);
    PORTB |= (1<<PB2);

    /* SPI enable, master, mode 0, MSB first, SCK = F_CPU/4 */
    SPCR = (1<<SPE) | (1<<MSTR);
    /* SPSR = (1<<SPI2X);  uncomment for SCK = F_CPU/2 */
}

static void mbi5024_write(uint16_t pattern)
{
    led_pattern = pattern;

    SPDR = (uint8_t)(pattern >> 8);        /* bits 15..8 -> OUT15..OUT8 */
    while (!(SPSR & (1<<SPIF)));
    SPDR = (uint8_t)(pattern & 0xFF);      /* bits 7..0  -> OUT7..OUT0  */
    while (!(SPSR & (1<<SPIF)));

    /* latch: rising edge on LE transfers shift register to outputs */
    LE_PORT |=  (1<<LE_BIT);
    LE_PORT &= ~(1<<LE_BIT);
}

void led_set(uint16_t pattern)        { mbi5024_write(pattern); }
void led_on(uint8_t n)                { mbi5024_write(led_pattern |  (1u << n)); }
void led_off(uint8_t n)               { mbi5024_write(led_pattern & ~(1u << n)); }
void led_toggle(uint8_t n)            { mbi5024_write(led_pattern ^  (1u << n)); }
void led_all_off(void)               { mbi5024_write(0x0000); }
void led_all_on(void)                { mbi5024_write(0xFFFF); }

int main(void)
{
    LE_DDR |= (1<<LE_BIT);
    OE_DDR |= (1<<OE_BIT);
    OE_PORT &= ~(1<<OE_BIT);    /* outputs enabled (OE low) */

    spi_init();
    led_all_off();

    uint16_t pattern = 0x0001;
    for (;;) {
        mbi5024_write(pattern);
        _delay_ms(150);
        pattern = (pattern << 1) | (pattern >> 15);   /* rotate left */
        if (pattern == 0) pattern = 0x0001;
    }
}