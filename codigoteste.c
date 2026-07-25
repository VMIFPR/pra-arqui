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

    // Registrador PC
    int programaCounter = 1;

    // Registradores
    int registradores[8] = {0};

    // Memória
    uint16_t memoria[65536] = {0};
    load_binary_to_memory(argv[1], memoria, sizeof(memoria));

    while (true)
    {
        // ================= FETCH =================
        uint16_t instrucao = memoria[programaCounter];

        // ================= DECODE =================
        uint16_t opcode = 0;
        uint16_t operando1 = 0;
        uint16_t operando2 = 0;
        uint16_t registradorDestino = 0;
        uint16_t registrador = 0;
        uint16_t imediato = 0;

        uint16_t tipoInstrucao = extract_bits(instrucao, 15, 1);

        if (tipoInstrucao == 0)
        {
            opcode = extract_bits(instrucao, 9, 6);
            registradorDestino = extract_bits(instrucao, 6, 3);
            operando1 = extract_bits(instrucao, 3, 3);
            operando2 = extract_bits(instrucao, 0, 3);
        }
        else
        {
            opcode = extract_bits(instrucao, 13, 2);
            registrador = extract_bits(instrucao, 10, 3);
            imediato = extract_bits(instrucao, 0, 10);
        }

        // ================= EXECUTE =================
        if (tipoInstrucao == 0)
        {
            switch (opcode)
            {
                case ADD:
                    registradores[registradorDestino] =
                        registradores[operando1] + registradores[operando2];
                    break;

                case SUB:
                    registradores[registradorDestino] =
                        registradores[operando1] - registradores[operando2];
                    break;

                case MUL:
                    registradores[registradorDestino] =
                        registradores[operando1] * registradores[operando2];
                    break;

                case DIV:
                    if (registradores[operando2] != 0)
                        registradores[registradorDestino] =
                            registradores[operando1] / registradores[operando2];
                    break;

                case CMP_EQUAL:
                    registradores[registradorDestino] =
                        registradores[operando1] == registradores[operando2];
                    break;

                case CMP_NEQ:
                    registradores[registradorDestino] =
                        registradores[operando1] != registradores[operando2];
                    break;

                case CMP_LESS:
                    registradores[registradorDestino] =
                        registradores[operando1] < registradores[operando2];
                    break;

                case CMP_GREATER:
                    registradores[registradorDestino] =
                        registradores[operando1] > registradores[operando2];
                    break;

                case CMP_LESS_EQ:
                    registradores[registradorDestino] =
                        registradores[operando1] <= registradores[operando2];
                    break;

                case CMP_GREATER_EQ:
                    registradores[registradorDestino] =
                        registradores[operando1] >= registradores[operando2];
                    break;

                case AND:
                    registradores[registradorDestino] =
                        registradores[operando1] & registradores[operando2];
                    break;

                case OR:
                    registradores[registradorDestino] =
                        registradores[operando1] | registradores[operando2];
                    break;

                case XOR:
                    registradores[registradorDestino] =
                        registradores[operando1] ^ registradores[operando2];
                    break;

                case SHL:
                    registradores[registradorDestino] =
                        registradores[operando1] << registradores[operando2];
                    break;

                case SHR:
                    registradores[registradorDestino] =
                        registradores[operando1] >> registradores[operando2];
                    break;

                case LOAD:
                    registradores[registradorDestino] =
                        memoria[registradores[operando1]];
                    break;

                case STORE:
                    memoria[registradores[operando1]] =
                        registradores[operando2];
                    break;

                case SYSCALL:
                    switch (registradores[0])
                    {
                        case 0:
                            exit(0);

                        case 1:
                            printf("%d\n", registradores[1]);
                            break;

                        case 2:
                            scanf("%d", &registradores[1]);
                            break;
                    }
                    break;
            }
        }
        else
        {
            switch (opcode)
            {
                case MOV:
                    registradores[registrador] = imediato;
                    break;

                case JUMP:
                    programaCounter = imediato;
                    continue;

                case JUMP_COND:
                    if (registradores[registrador] != 0)
                    {
                        programaCounter = imediato;
                        continue;
                    }
                    break;
            }
        }

        // ================= STORE / UPDATE PC =================
        programaCounter++;
    }

    return 0;
}