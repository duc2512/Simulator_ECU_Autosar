CC = gcc
CFLAGS = -Wall -I. -Icsvlib -IMCAL/Dio -IMCAL/Pwm -IMCAL/Adc -IMCAL/Can
SRC = main.c csvlib/csv_io.c MCAL/Dio/Dio.c MCAL/Pwm/Pwm.c MCAL/Adc/Adc.c MCAL/Can/Can.c IOHWAB/IoHwAb.c \
      Communication/CanIf/CanIf.c Communication/PduR/PduR.c Communication/Com/Com.c
OBJ = $(SRC:.c=.o)

all: ecu

ecu: $(SRC)
	$(CC) $(CFLAGS) -o $@ $(SRC)

clean:
	rm -f $(OBJ) ecu
