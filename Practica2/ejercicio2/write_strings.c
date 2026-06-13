#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <err.h>

int main(int argc, char *argv[])
{
	FILE *file = NULL;

	if (argc < 3)
	{
		fprintf(stderr, "Incorrect parameters\n");
		exit(1);
	}
	if ((file = fopen(argv[1], "w")) == NULL)
		err(2, "The input file %s could not be opened", argv[1]);

	for (int i = 2; i < argc; i++)
	{
		
 		//strlen(argv[i]) + 1: la longitud de la cadena más 1 para incluir el carácter nulo ('\0') de terminación.
		//no usamos sizeof porque argv[i] es un puntero, si fuera un char c[] si podriamos usarlo y el caracter nulo se incluye automaticamente.
		
		if (fwrite(argv[i], sizeof(char), strlen(argv[i]) + 1, file) != strlen(argv[i]) + 1)
		{
			fprintf(stderr, "Error al escribir %s", argv[i]);
			fclose(file);
			exit(EXIT_FAILURE);
		}
	}

	fclose(file);

	return 0;
}
