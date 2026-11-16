FIRMWARE := uart_clock
SOURCES := test_interupt.c led_driver.c hall_sensor.c

all:  firmware.bin 

 firmware.bin:  firmware.elf 
	avr-objcopy -O binary $< $@

 firmware.elf: ${SOURCES}
	avr-gcc -DF_CPU=13000000UL -mmcu=atmega328p -Os -o $@ $(SOURCES)

clean: 
	rm  firmware.bin  firmware.elf

install:  firmware.bin
	avrdude -p atmega328p -c usbasp -P usb -U flash:w:$<   
