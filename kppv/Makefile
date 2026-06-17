CC      = gcc
CFLAGS  = -W -Wall -pedantic -std=c89 -O2 -Iinclude $(shell pkg-config --cflags MLV)
LDFLAGS = $(shell pkg-config --libs MLV) -lm

EXEC = kppv

OBJ = main.o point.o kppv.o interface.o arbre_kd.o

all: $(EXEC)

$(EXEC): $(OBJ)
	$(CC) $^ -o $@ $(LDFLAGS)

main.o: main.c include/arbre_kd.h include/interface.h include/point.h
	$(CC) $(CFLAGS) -c $< -o $@

point.o: src/point.c include/point.h
	$(CC) $(CFLAGS) -c $< -o $@

kppv.o: src/kppv.c include/kppv.h include/point.h
	$(CC) $(CFLAGS) -c $< -o $@

interface.o: src/interface.c include/interface.h include/point.h include/kppv.h include/arbre_kd.h
	$(CC) $(CFLAGS) -c $< -o $@

arbre_kd.o: src/arbre_kd.c include/arbre_kd.h include/kppv.h include/point.h
	$(CC) $(CFLAGS) -c $< -o $@

generer: generer.c
	$(CC) -W -Wall -pedantic -std=c89 -O2 $< -o $@

mesure: mesure.c point.o kppv.o arbre_kd.o
	$(CC) -W -Wall -pedantic -std=c89 -O2 -Iinclude $^ -o $@ -lm

clean:
	rm -f $(EXEC) $(OBJ) generer mesure *~

.PHONY: all generer mesure clean
