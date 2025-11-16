#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define TAM 100

typedef struct {
  char *nombre;
  char *apellido;
  char *numero;
  char *correo;
} contacto;

contacto agenda[TAM];
int numCon = 0;

void menu() {
  printf("\nAGENDA DE CONTACTOS\n");
  printf("---MENU PRINCIPAL---\n");
  printf("1. Crear contacto.\n");
  printf("2. Buscar contacto.\n");
  printf("3. Eliminar contacto.\n");
  printf("4. Mostrar Agenda.\n");
  printf("5. Salir.\n");
  printf("Ingrese el número de la opción que desea realizar: ");
}

void mostrar(contacto agenda[], int numCom) {
    printf("\n=== Agenda de Contactos ===\n");
    for (int i = 0; i < numCon; i++) {
        printf("Contacto %d:\n", i + 1);
        printf("Nombre: %s\n", agenda[i].nombre);
        printf("Apellido: %s\n", agenda[i].apellido);
        printf("Número: %s\n", agenda[i].numero);
        printf("Correo: %s\n", agenda[i].correo);
        printf("--------------------------\n");
    }
}

void crear(contacto agenda[], int *numCon) {
  if (*numCon < TAM) {
    printf("\nCrear contacto.\n");
    agenda[*numCon].nombre = (char *)malloc(30 * sizeof(char));
    printf("Nombre: ");
    scanf("%29s", agenda[*numCon].nombre);

    agenda[*numCon].apellido = (char *)malloc(20 * sizeof(char));
    printf("Apellido: ");
    scanf("%19s", agenda[*numCon].apellido);

    agenda[*numCon].numero = (char *)malloc(11 * sizeof(char));
    printf("Número: ");
    scanf("%10s", agenda[*numCon].numero);

    agenda[*numCon].correo = (char *)malloc(30 * sizeof(char));
    printf("Correo: ");
    scanf("%29s", agenda[*numCon].correo);
    (*numCon)++;
    printf("Contacto creado.\n");
  } else {
    printf("Agenda llena.\n");
  }
}

void borrar(contacto agenda[], int *numCon) {
  char buscarNombre[30];
  printf("\nBorrar contacto.\n");
  printf("Ingrese el nombre del contacto que desea borrar: ");
  scanf("%29s", buscarNombre);
  for (int i = 0; i < *numCon; i++) {
    if ((strcmp(agenda[i].nombre, buscarNombre) == 0)) {
      printf("¿Está seguro de que quiere borrar este contacto?: (s/n)\n");
      char respuesta;
      scanf(" %c", &respuesta); // Lee un solo carácter
      if (respuesta == 's' || respuesta == 'S') {
        free(agenda[i].nombre);
        free(agenda[i].apellido);
        free(agenda[i].numero);
        free(agenda[i].correo);
        for (int j = i; j < *numCon - 1; j++) {
          agenda[j] = agenda[j + 1];
        }
        (*numCon)--;
        printf("Contacto borrado.\n");
      }
      return;
    }
  }
  printf("Contacto no encontrado.\n");
}

void buscar(contacto agenda[], int numCon) {
  char buscar[30];
  printf("\nBuscar contacto.\n");
  printf("Ingrese el nombre o número de teléfono del contacto que desea buscar: ");
  scanf("%29s", buscar);
  int encontrado = 0;
  for (int i = 0; i < numCon; i++) {
    if (strcmp(agenda[i].nombre, buscar) == 0 || strcmp(agenda[i].numero, buscar) == 0) {
      printf("Nombre: %s\n", agenda[i].nombre);
      printf("Apellido: %s\n", agenda[i].apellido);
      printf("Número: %s\n", agenda[i].numero);
      printf("Correo: %s\n", agenda[i].correo);
      encontrado = 1;
      break;
    }
  }
  if (!encontrado) {
    printf("Contacto no encontrado.\n");
  }
}

int main(void) {
  int opcion;

  contacto anahi = { .nombre = strdup("Anahi"), .apellido = strdup("Ramirez"), .numero = strdup("1234567890"), .correo = strdup("anahi@gmail.com") };
  contacto carol = { .nombre = strdup("Carol"), .apellido = strdup("Flores"), .numero = strdup("0987654321"), .correo = strdup("carol@gmail.com") };
  contacto juan = { .nombre = strdup("Juan"), .apellido = strdup("Perez"), .numero = strdup("4567890123"), .correo = strdup("juan@gmail.com") };
  contacto pedro = { .nombre = strdup("Pedro"), .apellido = strdup("Gonzalez"), .numero = strdup("7890123456"), .correo = strdup("pedro@gmail.com") };
  contacto noe = { .nombre = strdup("Noe"), .apellido = strdup("Martinez"), .numero = strdup("2345678901"), .correo = strdup("noe@gmail.com") };

  // Agregar los contactos predefinidos a la agenda
  agenda[numCon++] = anahi;
  agenda[numCon++] = carol;
  agenda[numCon++] = juan;
  agenda[numCon++] = pedro;
  agenda[numCon++] = noe;

  do {
    menu();
    scanf("%d", &opcion);
    switch (opcion) {
    case 1:
      printf("Crear contacto\n");
      crear(agenda, &numCon);
      break;
    case 2:
      printf("Buscar contacto\n");
      buscar(agenda, numCon);
      break;
    case 3:
      printf("Borrar contacto\n");
      borrar(agenda, &numCon);
      break;
    case 4:
      printf("Mostrar Agenda.\n");
      mostrar(agenda, numCon);
      break;
    case 5:
      printf("Saliendo de la agenda.\n");
      break;
    default:
      printf("La opción ingresada no es válida.\n");
      break;
    }
  } while (opcion != 5);
  return 0;
}
