#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <err.h>

/** Loads a string from a file.
 *
 * file: pointer to the FILE descriptor
 *
 * The loadstr() function must allocate memory from the heap to store
 * the contents of the string read from the FILE.
 * Once the string has been properly built in memory, the function returns
 * the starting address of the string (pointer returned by malloc())
 *
 * Returns: !=NULL if success, NULL if error
 */
char *loadstr(FILE *file)
{
	char ch;              // Variable para almacenar cada caracter leído del archivo.
    int length = 0;       // Longitud de la cadena leída.
    long start_pos = ftell(file); // Almacenar la posición inicial del archivo.

    // Calcular la longitud de la cadena leyendo caracter a caracter hasta encontrar '\0'.
    while (fread(&ch, sizeof(char), 1, file) == 1 && ch != '\0') {
        length++;
    }

    if (ch != '\0') { // Si no encontramos un '\0', significa que hubo un error de lectura o el archivo está corrupto/no es del formato adecuado.
        return NULL;
    }

    // Restaurar el puntero de posición al inicio de la cadena.
    fseek(file, start_pos, SEEK_SET);

    // Asignar memoria para almacenar la cadena, incluyendo el caracter nulo.
    char* str = (char*)malloc((length + 1) * sizeof(char));
    if (str == NULL) { // Si malloc falla, muestra un error.
        return NULL;
    }

    // Leer la cadena completa del archivo.  IMPORTANTE: length + 1
    if (fread(str, sizeof(char), length + 1, file) != (length + 1)) {
        free(str); // Libera la memoria si ocurre un error al leer.
        return NULL;
    }

    return str; // Retorna el puntero a la cadena leída.

}

int main(int argc, char *argv[])
{
	FILE *file;
    char *str;

    // Comprobar argumentos
    if (argc != 2) {
        fprintf(stderr, "Uso: %s \n", argv[0]);
        exit(EXIT_FAILURE);
    }

    // Abrir archivo en modo lectura
    file = fopen(argv[1], "r");
    if (file == NULL) {
        perror("Error al abrir el archivo");
        exit(EXIT_FAILURE);
    }

    // Leer cadenas y mostrarlas hasta el final del archivo.
    while ((str = loadstr(file)) != NULL) {
        printf("%s\n", str); // Imprimir la cadena
        free(str);          // ¡Liberar la memoria!
    }

    //Comprobamos si ha habido algún error.
    if(ferror(file)){
      perror("Error al leer el archivo");
      fclose(file);
      exit(EXIT_FAILURE);
    }

    fclose(file); // Cerrar el archivo
    return EXIT_SUCCESS; // Salida con éxito
}
