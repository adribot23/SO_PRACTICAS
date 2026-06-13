#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/types.h> // mode_t
#include <sys/stat.h>  //mode_t

void copy(int fdo, int fdd)
{
    char buffer[512];
    ssize_t bytes_leidos;

    while ((bytes_leidos = read(fdo, buffer, sizeof(buffer))) > 0)
    {
        ssize_t bytes_escritos = write(fdd, buffer, bytes_leidos);
        if (bytes_escritos == -1)
        {
            perror("Error al escribir en el archivo destino");
            exit(EXIT_FAILURE); // No cierro aquí, se cierran en main
        }
        if (bytes_escritos != bytes_leidos)
        {
            fprintf(stderr, "Error: Escritura incompleta.\n");
            exit(EXIT_FAILURE);
        }
    }

    if (bytes_leidos == -1)
    {
        perror("Error al leer del archivo origen");
        exit(EXIT_FAILURE); // No cierro, se cierran en main
    }
}

int main(int argc, char *argv[])
{

    if (argc < 3)
    {
        perror("Argumentos invalidos");
        exit(EXIT_FAILURE);
    }

    int fdo, fdd;
    if ((fdo = open(argv[1], O_RDONLY)) == -1)
    {
        perror("Error al abrir el archivo origen");
        exit(EXIT_FAILURE);
    }
    if ((fdd = open(argv[2], O_WRONLY | O_CREAT | O_TRUNC, 0644)) == -1)
    {
        perror("Error al abrir el archivo destino");
        close(fdo); // Cerrar origen antes de salir
        exit(EXIT_FAILURE);
    }

    copy(fdo, fdd);
    close(fdo);
    close(fdd);
    return 0;
}

// Permisos del archivo (modo 0644):
//  0   6   4   4
//  |   |   |   |
//  |   |   |   └── Permisos para "otros" (otros usuarios): lectura (4)
//  |   |   └────── Permisos para "grupo": lectura (4)
//  |   └────────── Permisos para "propietario": lectura (4) + escritura (2) = 6
//  └────────────── Indicador de número octal (prefijo 0)
//
// 6 = 1 1 0
//     r-w-x

// gdb -tui mi_programa
// break main
// print a
// next

/*
    Comprimir a .zip:          zip nombre_del_archivo.zip archivos_a_comprimir
    Descomprimir .zip:         unzip nombre_del_archivo.zip
    Comprobar contenido .zip:  zip -l nombre_del_archivo.zip
*/