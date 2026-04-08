#include "header.h"
#include <time.h>

// Menu for the testing.
char *menu =    "\n" \
                " ***********Please select the following options**********************\n" \
                " *    This is the memory operation menu (Lab 6)                     *\n" \
                " ********************************************************************\n" \
                " *    1. Write a double-word (32-bit) to the memory                 *\n"  \
                " ********************************************************************\n" \
                " *    2. Read a byte (8-bit) data from the memory                   *\n" \
                " *    3. Read a double-word (32-bit) data from the memory           *\n" \
                " ********************************************************************\n" \
                " *    4. Generate a memory dump from any memory location            *\n" \
                " ********************************************************************\n" \
                " *    e. To Exit, Type 'e'  or 'E'                                  *\n" \
                " ********************************************************************\n";

//---------------------------------------------------------------
// Generate a random number between 0x00 and 0xFF.
unsigned char rand_generator()
{
    return rand()%256;  // generate a random number between 0 and 255.
}
//---------------------------------------------------------------
void free_memory(char *base_address)
{
    free(base_address);  // free memory after use to avoid memory leakage.
    return;
}
//---------------------------------------------------------------
// Initialize the memory by allocating 1MB and filling it with random values
char *init_memory()
{
    unsigned int i;
    char *mem = malloc(MEM_SIZE);  // allocate the memory

    if (mem == NULL)
    {
        puts("Memory allocation failed.");
        exit(EXIT_FAILURE);
    }

    for (i = 0; i < MEM_SIZE; i++)
    {
        mem[i] = 0;
    }

    return mem;
}

//---------------------------------------------------------------
// Write a 32-bit double-word value into memory at the given offset
void write_dword(const char *base_address, const int offset, const unsigned int dword_data){
    char *address;

    // Check if the offset is outside the valid memory range
    if (offset < 0 || offset + 3 >= MEM_SIZE)
    {
        puts("Write failed: offset is out of memory range.");
        return;
    }

     // Calculate the actual memory address by adding the offset to the base address
    address = (char *)(base_address + offset);

    // Store as 4 bytes in little-endian order.
    address[0] = (char)(dword_data & 0xFF); // Least significant byte
    address[1] = (char)((dword_data >> 8) & 0xFF);
    address[2] = (char)((dword_data >> 16) & 0xFF);
    address[3] = (char)((dword_data >> 24) & 0xFF); // Most significant byte

    // Print a confirmation message showing what was written and where
    printf("DWORD %08Xh written to offset %08Xh\n", dword_data, (unsigned int)offset);
}
//---------------------------------------------------------------
// Read a single byte from memory at the given offset
unsigned char read_byte(const char *base_address, const int offset){
    unsigned char data;

    // Check if the offset is outside the valid memory range
    if (offset < 0 || offset >= MEM_SIZE)
    {
        puts("Read failed: offset is out of memory range.");
        return 0;
    }

    // Access the byte at the specified memory address
    data = (unsigned char)*(base_address + offset);

    // Print the value read in hexadecimal format
    printf("BYTE at offset %08Xh = %02Xh\n", (unsigned int)offset, data);
    return data;
}
//---------------------------------------------------------------
// Read a 32-bit double-word (4 bytes) from memory at the given offset
unsigned int read_dword(const char *base_address, const int offset){
    const unsigned char *address;
    unsigned int data;

    if (offset < 0 || offset + 3 >= MEM_SIZE)
    {
        puts("Read failed: offset is out of memory range.");
        return 0;
    }

    address = (const unsigned char *)(base_address + offset);
    data =  ((unsigned int)address[0]) |
           (((unsigned int)address[1]) << 8) |
           (((unsigned int)address[2]) << 16) |
           (((unsigned int)address[3]) << 24);

    printf("DWORD at offset %08Xh = %08Xh\n", (unsigned int)offset, data);
    return data;
}
//---------------------------------------------------------------
void memory_dump(const char *base_address, const int offset, unsigned int dumpsize){
    unsigned int i, j;
    unsigned int start;
    unsigned int end;
    unsigned char value;

    // Step 5: Generate a memory dump display starting from address "base_address + offset".
    //        i.e., Display the contents of dump_size bytes starting from  "base_address + offset"
    //        dump_size should be a parameter.
    //        The memory dump display should be similar to the screenshot on the lab manual.
    if (dumpsize < MIN_DUMP_SIZE || dumpsize > MEM_SIZE)
        dumpsize = MIN_DUMP_SIZE;  // make sure the min dumpsize is 256

    // Check if the offset is outside the valid memory range
    if (offset < 0 || offset >= MEM_SIZE)
    {
        puts("Dump failed: offset is out of memory range.");
        return;
    }

    // Set the starting position of the dump
    start = (unsigned int)offset;
    if (start + dumpsize > MEM_SIZE)
        end = MEM_SIZE;
    else
        end = start + dumpsize;

    // Loop through the memory 16 bytes at a time
    for (i = start; i < end; i += DUMP_LINE)
    {
        // Print the actual memory address for the current line
        printf("%08llX: ", (unsigned long long)(base_address + i));

        // Print 16 bytes in hexadecimal format
        for (j = 0; j < DUMP_LINE; j++)
        {
            if (i + j < end)
                printf("%02X ", (unsigned char)base_address[i + j]);
            else
                printf("   ");
        }

        printf(" --- ");

        // Print the ASCII representation of the 16 bytes
        for (j = 0; j < DUMP_LINE; j++)
        {
            if (i + j < end)
            {
                value = (unsigned char)base_address[i + j];

                // Print the character if it is printable, otherwise print '.'
                if (value >= 0x20 && value <= 0x7E)
                    printf("%c", value);
                else
                    printf(".");
            }
        }

        printf("\n");
    }

    return;

}

//---------------------------------------------------------------
void setup_memory()
{
    // Now we need to setup the memory controller for the computer system we
    // will build. Basic requirements:
    // 1. Memory size needs to be 1M Bytes
    // 2. Memory is readable/writable with Byte and Double-Word Operations.
    // 3. Memory can be dumped and shown on screen.
    // 4. Memory needs to be freed (released) at the end of the code.
    // 6. For lab 6, we need to have a user interface to fill in memory,
    //                                      read memory and do memory dump.
    char *mem = init_memory();  // initialize the memory.
    char options =0;
    unsigned int offset, dumpsize;
    char tempchar;
    unsigned int dword_data;      // 32-bit operation.
    do{
        if (options != 0x0a)  // if options has a return key input, skip it.
        {
            puts(menu); /* prints Memory Simulation */
            printf ("\nThe base address of your memory is: %I64Xh (HEX)\n", (long long unsigned int)(mem));  // output base memory first.
            puts("Please make a selection:");  // output base memory first.
        }
            options = getchar();

            switch (options)
            {
                case '1':  // write double word.
                    puts("Please input your memory's offset address (in HEX):");
                    scanf("%x", (unsigned int*)&offset);    // input an offset address (in HEX) to write.
                    puts("Please input your DOUBLE WORD data to be written (in HEX):");
                    scanf("%x", (unsigned int*)&dword_data);    // input data
                    write_dword (mem, offset, dword_data);  // write a double word to memory.
                    continue;
                case '2':  // read byte.
                    puts("Please input your memory's offset address (in HEX):");
                    scanf("%x", &offset);    // input an offset address (in HEX) to write.
                    read_byte(mem, offset);
                    continue;
                case '3':  // read double word.
                    puts("Please input your memory's offset address (in HEX):");
                    scanf("%x", &offset);    // input an offset address (in HEX) to write.
                    read_dword(mem, offset);
                    continue;
                case '4':  // generate memory dump starting at offset address (in HEX).
                    puts("Please input your memory's offset address (in HEX, should be a multiple of 0x10h):");
                    scanf("%x", &offset);    // input an offset address (in HEX) to start.
                    puts("Please input the size of the memory to be dumped (a number between 256 and 1024 ):");
                    scanf("%d", &dumpsize);    // The size of the memory dump
                    memory_dump(mem, offset, dumpsize);  // generate a memory dump display of dumpsize bytes.
                    continue;
                case 'e':
                case 'E':
                    puts("Code finished, press any key to exit");
                    free_memory(mem);
                    while ((tempchar = getchar()) != '\n' && tempchar != EOF);  // wait for the enter.
                    tempchar = getchar();
                    return;  // return to main program.
                default:
                    // puts("Not a valid entry, please try again");
                    continue;
            }
    }while (1);  // make sure the only exit is from 'e'.
    return;
}
