#include <unistd.h>
#include <stdio.h>
#include <string.h>
#include <bits/getopt_core.h>
#include "car5a.h"
#include "myf5a.h"
#include "io5a.h"

int main(int argc, char **argv){
    char *in_op = "std";
    char *out_op = "std";
    char *in_path = NULL;
    char *out_path = NULL;
    int op;
    int len = 0;

    while ((op = getopt(argc, argv, "hi:o:")) != -1) {
        switch (op) {
            case 'h':
                help();
                return 0;
            case 'i':
                in_op = optarg;
                if (strcmp(in_op, "txt") == 0 || strcmp(in_op, "bin") == 0) {
                    if (optind < argc && argv[optind][0] != '-') {
                        in_path = argv[optind++];
                    }
                    else {
                        fprintf(stderr, "Для ввода %s требуется путь.\n", in_op);
                        help();
                        return 1;
                    }
                }
                else{
                    fprintf(stderr, "ERROR: Можно выбрать только txt или bin\n");
                    help();
                    return 1;
                }
                break;
            case 'o':
                out_op = optarg;
                if (strcmp(out_op, "txt") == 0 || strcmp(out_op, "bin") == 0) {
                    if (optind < argc && argv[optind][0] != '-') {
                        out_path = argv[optind++];
                    }
                    else {
                        fprintf(stderr, "Для вывода %s требуется путь.\n", out_op);
                        help();
                        return 1;
                    }
                }
                else{
                    fprintf(stderr, "ERROR: Можно выбрать только txt или bin\n");
                    help();
                    return 1;
                }
                break;
            default:
                fprintf(stderr, "ERROR! Неизвестный флаг: -%c\n", op);
                help();
                return 1;
        }
    }

    Car *cars;
    
    
    if (input_handle(&cars, &len, in_path, in_op) == 1){
        return 1;
    }

    output_handle(cars, len, out_path, out_op);

    free_car_names(cars, len);
    free(cars);
    return 0;
}