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

        // DECODIFICAÇÃO COMEÇA AQUI

        tipoInstrucao = extract_bits(instrucao,15,1);

        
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
                    // TODO: implementar
                    break;

                case MUL:
                    // TODO: implementar
                    break;

                case DIV:
                    // TODO: implementar
                    break;

                case CMP_EQUAL:
                    // TODO: implementar
                    break;

                case CMP_NEQ:
                    // TODO: implementar
                    break;

                case LOAD:
                    // TODO: implementar
                    break;

                case STORE:
                    // TODO: implementar
                    break;

                default:
                    printf("Opcode R desconhecido: %d\n", opcode);
                    exit(1);
            }
        }
        
        else
        {
            opcode = extract_bits(instrucao,13,2);
            registrador = extract_bits(instrucao,10,3);
            imediato = extract_bits(instrucao,0,10);

            switch(opcode)
            {
                case JUMP:
                    // TODO: implementar
                    break;

                case JUMP_COND:
                    // TODO: implementar
                    break;

                case MOV:
                    // TODO: implementar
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