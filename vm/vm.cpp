#include "vm.h"
#include "../bytecode/bytecode.h"
using namespace std;

void VM::execute(const vector<uint32_t>& code)
{
    int ip = 0;
    while (ip < code.size())
    {
        OpCode op = static_cast<OpCode>(code[ip] >> 24 & 0xFF);
        int dest = code[ip] >> 16 & 0xFF;
        int src1 = code[ip] >> 8 & 0xFF;
        int src2 = code[ip] & 0xFF;
    

        switch (op)
        {
            case OpCode::LOAD_CONST:
                registers[dest] = src1;
                break;

            case OpCode::ADD:
                registers[dest] = registers[src1] + registers[src2];
                break;

            case OpCode::SUB:
                registers[dest] = registers[src1] - registers[src2];
                break;

            case OpCode::MUL:
                registers[dest] = registers[src1] * registers[src2];
                break;

            case OpCode::DIV:
                registers[dest] = registers[src1] / registers[src2];
                break;

            case OpCode::EQ:
                registers[dest] = (registers[src1] == registers[src2]);
                break;

            case OpCode::NE:
                registers[dest] = (registers[src1] != registers[src2]);
                break;

            case OpCode::LT:
                registers[dest] = (registers[src1] < registers[src2]);
                break;

            case OpCode::LE:
                registers[dest] = (registers[src1] <= registers[src2]);
                break;

            case OpCode::GT:
                registers[dest] = (registers[src1] > registers[src2]);
                break;

            case OpCode::GE:
                registers[dest] = (registers[src1] >= registers[src2]);
                break;

            case OpCode::AND:
                registers[dest] = registers[src1] && registers[src2];
                break;

            case OpCode::OR:
                registers[dest] = registers[src1] || registers[src2];
                break;

            case OpCode::JMP_FALSE:
                if (registers[dest] == 0)
                {
                    ip = src1;
                    continue;
                }
                break;
            
            case OpCode::JMP:
                ip = dest;
                continue;

            case OpCode::MOV:
                registers[dest] = registers[src1];
                break;

            case OpCode::PRINT:
                cout << registers[dest] << endl;
                break;
            default:
                throw runtime_error("Unknown opcode");
        }
        ip++;
    }
    
}