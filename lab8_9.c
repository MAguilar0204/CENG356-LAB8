/*
 * To change this license header, choose License Headers in Project Properties.
 * To change this template file, choose Tools | Templates
 * and open the template in the editor.
 */
// Please finish the following functions for lab 8.
// Lab 8 will perform the following functions:
//   1. Fetch the code stored in memory
//   2. Decode the code and prepare for the execution of the code.
//   3. Setup the execution function for CPU.

// Lab 9 will perform the following functions:
//   4. Execute the code stored in the memory and print the results.
#include "header.h"
#include "lab8header.h"
extern char *regNameTab[N_REG];
extern unsigned int PCRegister; // PC register, always pointing to the next instruction.

void CPU(unsigned char *mem){
    unsigned int machineCode = 0;
    unsigned char opcode = 0;
    PCRegister = CODESECTION;  // at the beginning, PCRegister is the starting point,
                       // it should be a global integer defined in header.h
    do{
      printf("\nPC:%x\n", PCRegister);
      machineCode = CPU_fetchCode(mem, PCRegister);
      if (machineCode == 0)  // quit the program when machineCode is 0, that is the end of the code.
          break;  // break the infinite loop.
      PCRegister += 4;                                                     // update the program counter
      opcode = CPU_Decode(machineCode);
      printf("Decoded Opcode is: %02X. \n", opcode);

      // Lab 9: Finish the execution of the code.
      // Only finish this part when the CPU_Decode is done.
      // CPU_Execution(opcode, machineCode, mem);
    }while (1);  // This is an infinite while loop
                 // When you fetch a machineCode of 00000000, the loop breaks.
    printRegisterFiles();     // After the code execution, print all the register contents on screen.
    printDataMemoryDump(mem); // After the code execution, print the memory dump of the data section.
}

// Lab 8 - Step 1. Finish the CPU_fectchCode function to
//         read the code section from memory and
//         get the 32-bit machine code from the memory.

// this function fetches a full instruction (4 bytes) from memory
// using the current PC offset
unsigned int CPU_fetchCode(char *mem, int codeOffset){

    // read a DWORD (4 bytes) from memory at the given offset
    unsigned int machineCode = 0;
    machineCode = read_dword(mem, codeOffset);
    return machineCode;
}


// Lab 8 - Step 2. Finish the CPU_Decode function to
//         decode the instruction and return the
//         opcode/function of the instruction.
//         Hints: Need to consider how to find the opcode/function from different types of instructions:
//                i.e., I-, J- and R-type instructions.
//                The return value should be a 6-bit bianry code.


// this function extracts the opcode from the instruction
// for normal instructions, opcode is the first 6 bits
// for R-type (opcode = 0), we return the function field instead
unsigned char CPU_Decode(unsigned int machineCode){


    unsigned char opcode = 0;

    // get the top 6 bits
    opcode = (machineCode & 0xFC000000) >> 26;   // top 6 bits

    // if it's R-type, use the last 6 bits (function field)
    if (opcode == 0x00){                         // R-type instruction
        opcode = machineCode & 0x0000003F;       // function field
    }

    return opcode;
}


// Lab 9: Finish the function CPU_Execution to run all the instructions.
void CPU_Execution(unsigned char opcode, unsigned int machineCode, char *mem){
    unsigned char rs = 0;
    unsigned char rt = 0;
    unsigned char rd = 0;
    int immediate = 0;
    unsigned int address = 0;

    switch (opcode)  // execute different functions when opcode is set differently.
    {
		// This is an example how lab will be executed. Please follow this example and finish exections of the code.
		// Hint: you need to implement the following instructions here:
		//       la, add, lb, bge, lw, sw, addi, j
        case 0b101111:   //"la" instruction.
            // assign the address rt = immediate address stored in machineCode;
            // first find the rt index in the register array.
            rt = (machineCode & 0x001F0000) >> 16;
            // assign the address stored in immediate field to regFile[rt];
            regFile[rt] = DATASECTION + (machineCode & 0x0000FFFF);  // get the last 16 bit as address.

            if (DEBUG_CODE){   // print the hints to the user in DEBUG_MODE
                printf("Code Executed: %08X\n", machineCode);
                printf("****** PC Register is %08X ******\n", PCRegister);
            }
            break;

        case 0b100000: //"lb" instruction or R-type add function
            if (((machineCode & 0xFC000000) >> 26) == 0x00) {   // R-type add
                rs = (machineCode & 0x03E00000) >> 21;
                rt = (machineCode & 0x001F0000) >> 16;
                rd = (machineCode & 0x0000F800) >> 11;

                regFile[rd] = regFile[rs] + regFile[rt];

                if (DEBUG_CODE){
                    printf("Code Executed: %08X\n", machineCode);
                    printf("%s = %08X\n", regNameTab[rd], regFile[rd]);
                }
            }
            else {   // lb
                rs = (machineCode & 0x03E00000) >> 21;
                rt = (machineCode & 0x001F0000) >> 16;
                immediate = machineCode & 0x0000FFFF;
                if (immediate & 0x8000)
                    immediate |= 0xFFFF0000;

                regFile[rt] = read_byte(mem, regFile[rs] + immediate);

                if (DEBUG_CODE){
                    printf("Code Executed: %08X\n", machineCode);
                    printf("%s = %08X\n", regNameTab[rt], regFile[rt]);
                }
            }
			break;

        case 0b110001: //"bge" instruction
            rs = (machineCode & 0x03E00000) >> 21;
            rt = (machineCode & 0x001F0000) >> 16;
            immediate = machineCode & 0x0000FFFF;
            if (immediate & 0x8000)
                immediate |= 0xFFFF0000;

            if (regFile[rs] >= regFile[rt]){
                PCRegister = immediate << 2;
            }

            if (DEBUG_CODE){
                printf("Code Executed: %08X\n", machineCode);
                printf("****** PC Register is %08X ******\n", PCRegister);
            }
            break;

        case 0b100011: //"lw" instruction
            rs = (machineCode & 0x03E00000) >> 21;
            rt = (machineCode & 0x001F0000) >> 16;
            immediate = machineCode & 0x0000FFFF;
            if (immediate & 0x8000)
                immediate |= 0xFFFF0000;

            regFile[rt] = read_dword(mem, regFile[rs] + immediate);

            if (DEBUG_CODE){
                printf("Code Executed: %08X\n", machineCode);
                printf("%s = %08X\n", regNameTab[rt], regFile[rt]);
            }
            break;

        case 0b101011: //"sw" instruction
            rs = (machineCode & 0x03E00000) >> 21;
            rt = (machineCode & 0x001F0000) >> 16;
            immediate = machineCode & 0x0000FFFF;
            if (immediate & 0x8000)
                immediate |= 0xFFFF0000;

            write_dword(mem, regFile[rs] + immediate, regFile[rt]);

            if (DEBUG_CODE){
                printf("Code Executed: %08X\n", machineCode);
            }
            break;

        case 0b001000: //"addi" instruction
            rs = (machineCode & 0x03E00000) >> 21;
            rt = (machineCode & 0x001F0000) >> 16;
            immediate = machineCode & 0x0000FFFF;
            if (immediate & 0x8000)
                immediate |= 0xFFFF0000;

            regFile[rt] = regFile[rs] + immediate;

            if (DEBUG_CODE){
                printf("Code Executed: %08X\n", machineCode);
                printf("%s = %08X\n", regNameTab[rt], regFile[rt]);
            }
            break;

        case 0b000010: //"j" instruction
            address = machineCode & 0x03FFFFFF;
            PCRegister = address << 2;

            if (DEBUG_CODE){
                printf("Code Executed: %08X\n", machineCode);
                printf("****** PC Register is %08X ******\n", PCRegister);
            }
            break;

        // Should never go to default part when complete. Otherwise, that is a mistake.
        default:
            printf("Wrong instruction! You need to fix this instruction %02X %08X\n", opcode,  machineCode);
            system("PAUSE");
            exit(3);  // exit the program if running here.
            break;
    }
}
// Lab 8 - Step 3. Print all the 32 registers in regFile and names saved in
//         regNameTab. For example, it should print
//         $zero = 0x00000000
//         $at  = ... ... etc.

// prints out all the registers and their values
// all values are 0 right now since we are not executing instructions yet
void printRegisterFiles(){
    int i = 0;

    puts("\n---- Register Files ----\n");
    for (i = 0; i < N_REG; i++){
        printf("%-5s = 0x%08X\n", regNameTab[i], regFile[i]);
    }
}

 // Lab 8 - Step 4. Call function memory_dump and pass the proper parameters to dump the first 256
//          bytes from Data section.

// prints the first 256 bytes of the data section
// this lets us see what was loaded into memory
void printDataMemoryDump(unsigned char *mem){
    puts("\n---- Data Memory Dump ----\n");
    memory_dump(mem, DATASECTION, 256);
}
