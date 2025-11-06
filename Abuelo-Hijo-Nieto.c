#include <stdlib.h>
#include <unistd.h>
#include <stdio.h>
#include <string.h>
#include <sys/wait.h>

int main() {
    pid_t pid, Hijo_pid, pid2, Hijo2_pid;
    int fd1[2]; // Comunicación abuelo-hijo
    int fd2[2]; // Comunicación hijo-nieto
    char buffer[80] = "";

    // Mensajes
    char saludoAbuelo[] = "Saludos del Abuelo.";
    char saludoPadre[]  = "Saludos del Padre..";
    char saludoHijo[]   = "Saludos del Hijo...";
    char saludoNieto[]  = "Saludos del Nieto..";

    // Crear pipes
    if (pipe(fd1) == -1 || pipe(fd2) == -1) {
        perror("Error al crear pipes");
        exit(EXIT_FAILURE);
    }

    pid = fork(); // Abuelo crea al Hijo

    if (pid < 0) {
        perror("Error al crear el proceso hijo");
        exit(EXIT_FAILURE);
    }

    if (pid == 0) {

        // Proceso Hijo
        pid2 = fork(); // Hijo crea al Nieto

        switch (pid2) {
            case -1:
                perror("Error al crear el proceso nieto");
                exit(EXIT_FAILURE);

            case 0:
                // NIETO
                close(fd2[1]); // Cierra escritura del pipe fd2 (padre → hijo)
                read(fd2[0], buffer, sizeof(buffer));
                printf("\t\tNIETO RECIBE mensaje de su padre: %s\n", buffer);
                close(fd2[0]);

                // Envía mensaje al padre (Hijo)
                printf("\t\tNIETO ENVÍA mensaje a su padre...\n");
                close(fd1[0]); // Cierra lectura
                write(fd1[1], saludoNieto, strlen(saludoNieto) + 1); // +1 para '\0'
                close(fd1[1]);
                break;

            default:
                // HIJO
                close(fd1[1]); // Cierra escritura (leer del abuelo)
                read(fd1[0], buffer, sizeof(buffer));
                printf("\tHIJO RECIBE mensaje del ABUELO: %s\n", buffer);
                close(fd1[0]);

                // Envía mensaje al Nieto
                close(fd2[0]); // Cierra lectura
                write(fd2[1], saludoPadre, strlen(saludoPadre) + 1);
                close(fd2[1]);

                Hijo2_pid = wait(NULL); // Espera a que Nieto termine

                // Recibe respuesta del Nieto
                close(fd1[1]); // Cierra escritura (leer del Nieto)
                read(fd1[0], buffer, sizeof(buffer));
                printf("\tHIJO RECIBE mensaje de su hijo: %s\n", buffer);
                close(fd1[0]);

                // Envía mensaje al Abuelo
                printf("\tHIJO ENVÍA mensaje al ABUELO...\n");
                close(fd2[0]); // Cierra lectura
                write(fd2[1], saludoHijo, strlen(saludoHijo) + 1);
                close(fd2[1]);
                break;
        }

    } else {
        // Proceso Abuelo
        printf("ABUELO ENVÍA mensaje al HIJO...\n");
        close(fd1[0]); // Cierra lectura
        write(fd1[1], saludoAbuelo, strlen(saludoAbuelo) + 1);
        close(fd1[1]);

        Hijo_pid = wait(NULL); // Espera a que el hijo termine

        // Recibe mensaje final del Hijo
        close(fd2[1]); // Cierra escritura
        read(fd2[0], buffer, sizeof(buffer));
        printf("EL ABUELO RECIBE mensaje del HIJO: %s\n", buffer);
        close(fd2[0]);
    }

    return 0;
}