#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <time.h>

//////////////// Define constant ////////////////

#define ROM_START_ADDRESS 0x200 // start address of the ROM in memory
#define ROM_END_ADDRESS 0xFFF // end address of the ROM in memory
#define FONSET_START_ADDRESS 0x50 // start address of the fontset in memory
#define FONTSET_SIZE 80 // size of the fontset
#define high 32
#define width 64

uint8_t fontset[FONTSET_SIZE] = { // define the fontset of the chip8, for each letter, a sprite of 5 bytes
	0xF0, 0x90, 0x90, 0x90, 0xF0, // 0
	0x20, 0x60, 0x20, 0x20, 0x70, // 1
	0xF0, 0x10, 0xF0, 0x80, 0xF0, // 2
	0xF0, 0x10, 0xF0, 0x10, 0xF0, // 3
	0x90, 0x90, 0xF0, 0x10, 0x10, // 4
	0xF0, 0x80, 0xF0, 0x10, 0xF0, // 5
	0xF0, 0x80, 0xF0, 0x90, 0xF0, // 6
	0xF0, 0x10, 0x20, 0x40, 0x40, // 7
	0xF0, 0x90, 0xF0, 0x90, 0xF0, // 8
	0xF0, 0x90, 0xF0, 0x10, 0xF0, // 9
	0xF0, 0x90, 0xF0, 0x90, 0x90, // A
	0xE0, 0x90, 0xE0, 0x90, 0xE0, // B
	0xF0, 0x80, 0x80, 0x80, 0xF0, // C
	0xE0, 0x90, 0x90, 0x90, 0xE0, // D
	0xF0, 0x80, 0xF0, 0x80, 0xF0, // E
	0xF0, 0x80, 0xF0, 0x80, 0x80  // F
};

typedef struct chip8{
	uint8_t registers[16];
	uint8_t memory[ROM_END_ADDRESS];
	uint16_t index;
	uint16_t pc;
	uint16_t stack[16];
	uint8_t sp;
	uint8_t delayTimer;
	uint8_t soundTimer;
	uint8_t keypad[16];
	uint32_t video[width*high];
	uint16_t opcode;
}chip8;

//////////////// Define instructions ////////////////

void OP(chip8* core, uint16_t instruction) { // find the instruction and execute it 
	if (instruction==0x00E0){ // clear screen
		memset(core->video, 0, width*high);
	}
	else if (instruction==0x00EE){ // return from a subroutine
		core->sp -=1;
		core->pc = core->stack[core->sp];
	}
	else if (instruction/0x1000==1){ // JMP to nnn where instruction is 1nnn
		core->pc = instruction%0x1000; // keep nnn which is the rest of the euclidien division
	}
	else if (instruction/0x1000==2){ // CALL to nnn where instruction is 2nnn
		core->stack[core->sp] = core->pc+2; // add to stack the next pc
		core->sp += 1;
		core->pc = instruction%0x1000; // keep nnn which is the rest of the euclidien division
	}
	else if (instruction/0x1000==3){ // skip next instruction if the current on is 3xkk and Vx == kk
		int x = (instruction%0x1000)/0x100;
		int kk = instruction%0x100;
		if (core->registers[x]==kk){
			core->pc += 2;
		};
	}
}


//////////////// Define functions ////////////////

uint8_t random_bytes(){ // choose a random bytes
	srand(time(NULL));
	return rand() % 0xFF;
}

void show_memory(const uint8_t* memory){ // show the memory value
	for(int i; i<=ROM_END_ADDRESS; i+=2){
		printf("%02x%02x ", memory[i], memory[i+1]);
	};
	printf("\n");
};

void load_ROM(const char* filename,chip8* core) {

	char s[32] = "ROM/"; 
	strcat(s, filename);
	FILE *flux = fopen(s, "rb"); // rb car fichier binaire

	if (!flux){
		printf("Ouverture de la ROM impossible\n");
	} else {
		printf("Copie de la mémoire en cours\n");

		int c; // On prend le type int car ici on lit des entiers en hexa
		int i = 0;
		while ((c=fgetc(flux))!=EOF) { // cte de stdio.h qui vaut -1 en find e fichier 
			core->memory[ROM_START_ADDRESS + i] = c;
			i ++;
		};
		fclose(flux);	
		printf("Copie de la mémoire réussie\n");
	}
};

void load_fontset(chip8* core){
	for(int i; i<FONTSET_SIZE; i++){
		core->memory[FONSET_START_ADDRESS+i] = fontset[i];
	};
}


chip8* initialize_core() {
	chip8* core = calloc(1, sizeof(chip8)); // set up of the cip8 core
	load_ROM("br8kout.ch8",core); // load ROM into core memory
	load_fontset(core); // load fontset
	core->pc = ROM_START_ADDRESS; // set up the first instruction
	return core;
}

void free_chip8(chip8* core) {
	free(core);
	core=NULL;
}

int main(){
	chip8* core = initialize_core();

	show_memory(core->memory); // show the actual memory
	printf("%02x\n", core->pc);
	core->registers[2] = 0xFF;
	OP(core, 0x32AF);
	printf("%02x\n", core->pc);

	free_chip8(core); // free the core's data
	return 0;
};