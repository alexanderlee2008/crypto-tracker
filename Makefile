CC = gcc
CFLAGS = -I$(shell brew --prefix cjson)/include
LDFLAGS = -L$(shell brew --prefix cjson)/lib -lcurl -lcjson

tracker: http.o json.o main.o
	$(CC) http.o json.o main.o -o tracker $(LDFLAGS)

http.o: http.c http.h
	$(CC) -c http.c -o http.o $(CFLAGS)

json.o: json.c json.h
	$(CC) -c json.c -o json.o $(CFLAGS)

main.o: main.c http.h json.h
	$(CC) -c main.c -o main.o $(CFLAGS)

clean:
	rm -f *.o tracker