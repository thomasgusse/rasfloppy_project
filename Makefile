CC = gcc
CXX = g++
CFLAGS = -Wall -Wextra -pthread
CXXFLAGS = -Wall -Wextra

TARGET = rasfloppy
SIM_TARGET = rasfloppy_sim

# timer.o est fourni séparément et n'a pas de timer.c correspondant.
OBJS = main.o floppy_driver.o read_smf.o timer.o
SIM_OBJS = main.sim.o floppy_driver.sim.o read_smf.sim.o \
	sim/wiringpi_mock.o sim/timer_mock.o

.DEFAULT_GOAL := all
.PHONY: all sim clean

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(LDFLAGS) -o $@ $(OBJS) -pthread -lwiringPi

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

main.o: main.c floppy_driver.h read_smf.h
floppy_driver.o: floppy_driver.c floppy_driver.h timer.h
read_smf.o: read_smf.cpp read_smf.h

%.sim.o: %.c
	$(CC) $(CFLAGS) -Isim -c $< -o $@

%.sim.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

main.sim.o: main.c floppy_driver.h read_smf.h
floppy_driver.sim.o: floppy_driver.c floppy_driver.h timer.h sim/wiringPi.h
read_smf.sim.o: read_smf.cpp read_smf.h

sim/%.o: sim/%.c
	$(CC) $(CFLAGS) -I. -Isim -c $< -o $@

sim/wiringpi_mock.o: sim/wiringpi_mock.c sim/wiringPi.h
sim/timer_mock.o: sim/timer_mock.c timer.h sim/wiringPi.h

timer.o:
	@test -f $@ || { echo "Erreur : timer.o fourni est introuvable."; exit 1; }

sim: $(SIM_TARGET)

$(SIM_TARGET): $(SIM_OBJS)
	$(CXX) $(LDFLAGS) -o $@ $(SIM_OBJS) -pthread -lm

clean:
	rm -f main.o floppy_driver.o read_smf.o main.sim.o floppy_driver.sim.o \
		read_smf.sim.o \
		sim/wiringpi_mock.o sim/timer_mock.o $(TARGET) $(SIM_TARGET) \
		steps.log sortie.wav
