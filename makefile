# Makefile para STC8H8K64U con SDCC en Linux
# Autor: usuario1 | Tutor: Qwen

MCU       = stc8g
CC        = sdcc
CFLAGS    = -mmcs51 --model-small --out-fmt-ihx --opt-code-size
TARGET    = 13LCD
SERIAL    = /dev/ttyUSB0
BAUD      = 115200

# Regla principal
all: $(TARGET).hex

# Compilar el código fuente
$(TARGET).hex: $(TARGET).c stc8h.h
	$(CC) $(CFLAGS) $< -o $@

# Programar el microcontrolador con stcgal
flash: $(TARGET).hex
	stcgal -p $(SERIAL) -P $(MCU) -b $(BAUD) $<

# Limpiar archivos generados
clean:
	rm -f *.hex *.ihx *.rel *.lst *.sym *.asm *.mem *.lk *.map *.rst *.bin

# Verificar que el archivo HEX se generó
check: $(TARGET).hex
	@echo "=== Contenido del archivo HEX ==="
	@head -n 5 $(TARGET).hex
	@echo "..."
	@wc -l $(TARGET).hex

# Mostrar tamaño real del firmware
size: $(TARGET).hex
	@echo "=== Tamaño del firmware ==="
	@grep "ROM/EPROM/FLASH" $(TARGET).mem | awk '{printf "Flash (ROM): %s bytes de %s (%.2f%%)\n", $$4, $$5, $$4/$$5*100}'
	@grep "Stack starts" $(TARGET).mem | awk '{print "Stack disponible:", $$10, "bytes"}'
	@echo ""
	@echo "=== Layout de RAM ==="
	@head -18 $(TARGET).mem | tail -16

.PHONY: all flash clean check size
