#include "Opcode.h"
#include "library/log.h"

void Mem::proc_memory_table(const AsmCommand& com, int16_t& dest, const int16_t src) {

    switch (com.opcode) {
        case OPCODE::MOV_R_RM:
        case OPCODE::MOV_IMM_R: {
            move(dest, src);
        }
        break;
        case OPCODE::CMP_R_RM: {
            compare(dest, src);
        }
        break;
        case OPCODE::SUB_R_RM: {
            sub(dest, src);
        }
        break;
        // In this case for these instructions opcode is same.
        // The difference between them, can be only determined in reg field
        // case OPCODE::CMP_IMM_RM
        // case OPCODE::SUB_IMM_RM:
        case OPCODE::ADD_IMM_RM: {

            switch (com.reg) {
                case REG_COM::ADD: {
                    add(dest, src);
                }
                break;
                case REG_COM::SUB: {
                    sub(dest, src);
                }
                break;
                case REG_COM::CMP: {
                    compare(dest, src);
                }
                break;
                default: {
                    Iva::log_error("Intruction was not found");
                }
            };
        }
        break;
        default: {
        }
        break;
    };
    IP += com.size;
}
