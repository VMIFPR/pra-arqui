#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>

#include "lib.h"
#include "ins.h"


int main(int argc, char **argv)
{
    if (argc != 2)
    {
        printf("usage: %s [bin_name]\n", argv[0]);
        exit(1);
    }


    uint16_t programaCounter = 0;

    int registradores[8] = {0};

    uint16_t memoria[65536] = {0};


    load_binary_to_memory(argv[1], memoria, sizeof(memoria));


    while (true)
    {

        uint16_t instrucao = memoria[programaCounter];

        printf("PC=%d Instrucao=%04X\n",
               programaCounter,
               instrucao);



        uint16_t opcode;
        uint16_t tipoInstrucao;

        uint16_t registradorDestino;
        uint16_t operando1;
        uint16_t operando2;

        uint16_t registrador;
        uint16_t imediato;



        // ================= DECODE =================


        tipoInstrucao = extract_bits(instrucao,15,1);



        // Tipo R
        if(tipoInstrucao == 0)
        {

            opcode = extract_bits(instrucao,9,6);

            registradorDestino = extract_bits(instrucao,6,3);
            operando1 = extract_bits(instrucao,3,3);
            operando2 = extract_bits(instrucao,0,3);



            switch(opcode)
            {

                case ADD:

                    registradores[registradorDestino] =
                    registradores[operando1] +
                    registradores[operando2];

                    break;



                case SUB:

                    registradores[registradorDestino] =
                    registradores[operando1] -
                    registradores[operando2];

                    break;



                case MUL:

                    registradores[registradorDestino] =
                    registradores[operando1] *
                    registradores[operando2];

                    break;



                case DIV:

                    if(registradores[operando2] == 0)
                    {
                        printf("Erro: divisao por zero\n");
                        exit(1);
                    }


                    registradores[registradorDestino] =
                    registradores[operando1] /
                    registradores[operando2];

                    break;



                case CMP_EQUAL:

                    registradores[registradorDestino] =
                    (registradores[operando1] ==
                     registradores[operando2]);

                    break;



                case CMP_NEQ:

                    registradores[registradorDestino] =
                    (registradores[operando1] !=
                     registradores[operando2]);

                    break;



                case LOAD:

                    registradores[registradorDestino] =
                    memoria[registradores[operando1]];

                    break;



                case STORE:

                    memoria[registradores[operando1]] =
                    registradores[operando2];

                    break;



                default:

                    printf("Opcode R desconhecido: %d\n", opcode);
                    exit(1);
            }

        }



        // Tipo I
        else
        {

            opcode = extract_bits(instrucao,13,2);

            registrador = extract_bits(instrucao,10,3);

            imediato = extract_bits(instrucao,0,10);



            switch(opcode)
            {


                case JUMP:

                    programaCounter = imediato;

                    continue;



                case JUMP_COND:

                    if(registradores[registrador] != 0)
                    {
                        programaCounter = imediato;
                        continue;
                    }

                    break;



                case MOV:

                    registradores[registrador] = imediato;

                    break;



                case SYSCALL:

                    switch(registradores[0])
                    {

                        case 0:

                            printf("Programa finalizado\n");
                            exit(0);


                        case 1:

                            printf("%d\n",
                            registradores[1]);

                            break;


                        case 2:

                            scanf("%d",
                            &registradores[1]);

                            break;

                    }

                    break;



                default:

                    printf("Opcode I desconhecido: %d\n", opcode);
                    exit(1);

            }

        }



        programaCounter++;

    }


    return 0;
}