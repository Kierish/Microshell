run: microshell
	./microshell

microshell: microshell.c
	gcc -g -Wall -Wextra -std=c99 -o microshell microshell.c 

clean:
	rm -f microshell