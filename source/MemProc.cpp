#include "Opcode.h"
#include "library/log.h"

void Mem::proc_memory_table(const AsmCommand& com, int16_t& dest, const int16_t src) {

    switch (com.opcode) {
        case OPCODE::MOV_R_RM:
        case OPCODE::MOV_IMM_RM:
        case OPCODE::MOV_IMM_R: {
            move(dest, src);
        }
        break;
        case OPCODE::CMP_IMM_ACML:
        case OPCODE::CMP_R_RM: {
            compare(dest, src);
        }
        break;
        case OPCODE::SUB_IMM_ACML:
        case OPCODE::SUB_R_RM: {
            sub(dest, src);
        }
        break;
        case OPCODE::ADD_IMM_ACML:
        case OPCODE::ADD_R_RM: {
            add(dest, src);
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
        case OPCODE::RET_JNE_JNZ:
        case OPCODE::RET_JE_JZ:
        case OPCODE::RET_JL_JNGE:
        case OPCODE::RET_JLE_JNG:
        case OPCODE::RET_JB_JNAE:
        case OPCODE::RET_JBE_JNA:
        case OPCODE::RET_JP_JPE:
        case OPCODE::RET_JO:
        case OPCODE::RET_JS:
        case OPCODE::RET_JNL_JGE:
        case OPCODE::RET_JNLE_JG:
        case OPCODE::RET_JNB_JAE:
        case OPCODE::RET_JNBE_JA:
        case OPCODE::RET_JNP_JPO:
        case OPCODE::RET_JNO:
        case OPCODE::RET_JNS:
        case OPCODE::RET_LOOP:
        case OPCODE::RET_JCXZ:
        case OPCODE::RET_LOOPZ_LOOPE:
        case OPCODE::RET_LOOPNZ_LOOPNE: { // This can be bad for label mode but keep it to track jmps for cycles
          jump(src);
        } break;
        default: {
        }
        break;
    };
    IP += com.size;
}
