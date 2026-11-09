FIRMWARE := uart_clock
SOURCES := ${FIRMWARE}/main.c

all: ${FIRMWARE}/firmware.bin 

${FIRMWARE}/firmware.bin: ${FIRMWARE}/firmware.elf 
	avr-objcopy -O binary $< $@

${FIRMWARE}/firmware.elf: ${SOURCES}
	avr-gcc -DF_CPU=13000000 -mmcu=atmega328p -Os -o $@ ${SOURCES}

clean: 
	rm ${FIRMWARE}/firmware.bin ${FIRMWARE}/firmware.elf

install: ${FIRMWARE}/firmware.bin
	avrdude -p atmega328p -c usbasp -P usb -U flash:w:$<   
