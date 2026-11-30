#include "calculator.h"
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int main(int argc, char *argv[]) {
    CLIENT *cl;
    floatpair args;
    float *result;
    char op;
    int choice;
    int input;

    if (argc != 2) {
        fprintf(stderr, "Usage: %s <server_host>\n", argv[0]);
        exit(1);
    }

    cl = clnt_create(argv[1], CALCULATOR_PROG, CALCULATOR_VERS, "udp");
    if (cl == NULL) {
        clnt_pcreateerror(argv[1]);
        exit(1);
    }

    do {
        printf("\n=== Calculatrice RPC ===\n");
        printf("1. Addition (+)\n");
        printf("2. Soustraction (-)\n");
        printf("3. Multiplication (*)\n");
        printf("4. Division (/)\n");
        printf("5. Puissance (^)\n");
        printf("6. Modulo (%%)\n");
        printf("7. Racine carree (s)\n");
        printf("0. Quitter\n");
        printf("Votre choix: ");

        if (scanf("%d", &choice) != 1) {
            fprintf(stderr, "Erreur: choix invalide.\n");
            while ((input = getchar()) != '\n' && input != EOF) {
            }
            if (input == EOF) {
                break;
            }
            continue;
        }

        if (choice == 0) {
            break;
        }

        switch (choice) {
            case 1: op = '+'; break;
            case 2: op = '-'; break;
            case 3: op = '*'; break;
            case 4: op = '/'; break;
            case 5: op = '^'; break;
            case 6: op = '%'; break;
            case 7: op = 's'; break;
            default:
                fprintf(stderr, "Erreur: choix invalide.\n");
                continue;
        }

        if (op == 's') {
            printf("Entrez un operande: ");
            if (scanf("%f", &args.a) != 1) {
                fprintf(stderr, "Erreur: operande invalide.\n");
                while ((input = getchar()) != '\n' && input != EOF) {
                }
                if (input == EOF) {
                    break;
                }
                continue;
            }
            args.b = 0.0f;
        } else {
            printf("Entrez deux operandes: ");
            if (scanf("%f %f", &args.a, &args.b) != 2) {
                fprintf(stderr, "Erreur: operandes invalides.\n");
                while ((input = getchar()) != '\n' && input != EOF) {
                }
                if (input == EOF) {
                    break;
                }
                continue;
            }
        }

        if (!isfinite(args.a) || (op != 's' && !isfinite(args.b))) {
            fprintf(stderr, "Erreur: les operandes doivent etre des nombres finis.\n");
            continue;
        }

        switch (op) {
            case '+': result = add_1(&args, cl); break;
            case '-': result = sub_1(&args, cl); break;
            case '*': result = mul_1(&args, cl); break;
            case '/': result = div_1(&args, cl); break;
            case '^': result = pow_1(&args, cl); break;
            case '%': result = mod_1(&args, cl); break;
            case 's': result = sqrt_1(&args, cl); break;
            default:
                fprintf(stderr, "Erreur: operation invalide.\n");
                continue;
        }

        if (result == NULL) {
            clnt_perror(cl, "RPC call failed");
        } else if (!isfinite(*result)) {
            if (op == '/' && args.b == 0.0f) {
                fprintf(stderr, "Erreur: division par zero.\n");
            } else if (op == '%' && args.b == 0.0f) {
                fprintf(stderr, "Erreur: modulo par zero.\n");
            } else if (op == 's' && args.a < 0.0f) {
                fprintf(stderr, "Erreur: racine carree d'un nombre negatif.\n");
            } else {
                fprintf(stderr, "Erreur: operation mathematique invalide ou resultat hors limites.\n");
            }
        } else {
            printf("Result: %.2f\n", *result);
        }
    } while (choice != 0);

    printf("Au revoir.\n");
    clnt_destroy(cl);
    return 0;
}
