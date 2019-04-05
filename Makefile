CFLAGS = -g -Wall
objects = beedemo.o buffer.o utils.o mem_alloc.o msglist.o \
		  serial.o interf.o system_s.o bee_func.o sema.o

beedemo: $(objects)
	gcc $(CFLAGS) -o beedemo $(objects) -lpthread  -D_LIBC_REENTRANT

beedemo.o: beedemo.c beedemo.h  def.h serial.h \
				interf.h bee_func.h buffer.h msglist.h sema.h
	gcc $(CFLAGS) -c $^ 

buffer.o: buffer.c buffer.h  mem_alloc.h sema.h def.h 
	gcc $(CFLAGS) -c $^

utils.o: utils.c utils.h
	gcc $(CFLAGS) -c $^

mem_alloc.o: mem_alloc.c mem_alloc.h
	gcc $(CFLAGS) -c $^

msglist.o: msglist.c msglist.h def.h
	gcc $(CFLAGS) -c $^

serail.o: serial.c serial.h beedemo.h def.h sema.h
	gcc $(CFLAGS) -c $^

interf.o: interf.c interf.h msglist.h utils.h def.h \
			beedemo.h serial.h bee_func.h sema.h
	gcc $(CFLAGS) -c $^


system_s.o: system_s.c system_s.h beedemo.h
	gcc $(CFLAGS) -c $^

sema.o: sema.c sema.h def.h
	gcc $(CFLAGS) -c $^
	
bee_func.o: bee_func.c bee_func.h serial.h sema.h beedemo.h \
			utils.h system_s.h buffer.h msglist.h mem_alloc.h 
	gcc $(CFLAGS) -c $^
	
tar: rmtar
	tar cvzf ./beedemo.tar.gz  *.h *.c Makefile CHANGELOG README

rmtar:
	rm -f ./deedemo.tar.gz *~
.PHONY: clean
clean:
	rm -f beedemo $(objects) *.gch
cgch:
	rm -f *.gch
