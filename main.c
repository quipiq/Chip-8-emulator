#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

#define START_MEMORY 0x200 // Adresse de départ de lecture dans le mémoire
#define END_MEMORY 0x1000 // Adresse de fin de lecture dans le mémoire

typedef struct chip8{
	uint8_t registers[16];
	uint8_t memory[END_MEMORY];
	uint16_t index;
	uint16_t pc;
	uint16_t stack[16];
	uint8_t sp;
	uint8_t delayTimer;
	uint8_t soundTimer;
	uint8_t keypad[16];
	uint32_t video[64*32];
	uint16_t opcode;
}chip8;

void show_memory(const uint8_t* memory){ // Montre la valeur de la mémoire
	for(int i; i<END_MEMORY; i+=2){
		printf("%02x%02x ", memory[i], memory[i+1]);
	};
};

void load_ROM(const char* filename,uint8_t memory[END_MEMORY]) {

	FILE *flux = fopen(filename, "rb"); // rb car fichier binaire

	if (!flux){
		printf("Ouverture de la ROM impossible\n");
		//return NULL;
	}
	else {
		printf("Copie de la mémoire en cours\n");

	//uint8_t* memory = calloc(END_MEMORY, 1);
		int c; // On prend le type int car ici on lit des entiers en hexa
		int i = 0;
		while ((c=fgetc(flux))!=EOF) { // cte de stdio.h qui vaut -1 en find e fichier 
			memory[START_MEMORY + i] = c;
			i ++;
		};
		fclose(flux);	
		printf("Copie de la mémoire réussie\n");

	//return memory;
	}
};

int main(){
	chip8* core = malloc(sizeof(chip8));
	load_ROM("br8kout.ch8",core->memory); // load ROM into core memory
	show_memory(core->memory); // show the actual memory
	return 0;
};