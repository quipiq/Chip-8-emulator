#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <time.h>
#include <stdbool.h>

//////////////// Define constant ////////////////

#define ROM_START_ADDRESS 0x200 // start address of the ROM in memory
#define ROM_END_ADDRESS 0xFFF // end address of the ROM in memory
#define FONSET_START_ADDRESS 0x50 // start address of the fontset in memory
#define FONTSET_SIZE 80 // size of the fontset
#define height 32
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
	uint32_t video[width*height];
	uint16_t opcode;
}chip8;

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

//////////////// Define instructions ////////////////

void OP(chip8* core) { // find the instruction and execute it 
	if (core->opcode==0x00E0){ // clear screen
		memset(core->video, 0, width*height);
	}
	else if (core->opcode==0x00EE){ // return from a subroutine
		core->sp -=1;
		core->pc = core->stack[core->sp];
	}
	else if (core->opcode/0x1000==1){ // JMP to nnn where instruction is 1nnn
		core->pc = core->opcode%0x1000; // keep nnn which is the rest of the euclidien division
	}
	else if (core->opcode/0x1000==2){ // CALL to nnn where instruction is 2nnn
		core->stack[core->sp] = core->pc+2; // add to stack the next pc
		core->sp += 1;
		core->pc = core->opcode%0x1000; // keep nnn which is the rest of the euclidien division
	}
	else if (core->opcode/0x1000==3){ // when 3xkk skip next instruction if Vx == kk
		int Vx = (core->opcode%0x1000)/0x100;
		int kk = core->opcode%0x100;
		if (core->registers[Vx]==kk){
			core->pc += 2; // skip instruction is the same as increment pc by 2
		};
	}
	else if (core->opcode/0x1000==4){ // when 4xkk skip next instruction if Vx != kk
		int Vx = (core->opcode%0x1000)/0x100;
		int kk = core->opcode%0x100;
		if (core->registers[Vx]!=kk){
			core->pc += 2; // skip instruction is the same as increment pc by 2
		};
	}
	else if ((core->opcode/0x1000==5) && (core->opcode%0x10==0)){ // when 5xy0 skip next instruction if Vx == Vy
		int Vx = (core->opcode%0x1000)/0x100;
		int Vy = (core->opcode%0x100)/0x10;
		if (core->registers[Vx]==core->registers[Vy]){
			core->pc += 2; // skip instruction is the same as increment pc by 2
		};
	}
	else if (core->opcode/0x1000==6){ // when 6xkk set up Vx to kk
		int Vx = (core->opcode%0x1000)/0x100;
		int kk = core->opcode%0x100;
		core->registers[Vx] = kk;
	}
	else if (core->opcode/0x1000==7){ // when 7xkk increment Vx by kk
		int Vx = (core->opcode%0x1000)/0x100;
		int kk = core->opcode%0x100;
		core->registers[Vx] += kk;
	}
	else if ((core->opcode/0x1000==8) && (core->opcode%0x10==0)){ // when 8xy0 set up Vx = Vy
		int Vx = (core->opcode%0x1000)/0x100;
		int Vy = (core->opcode%0x100)/0x10;
		core->registers[Vx]=core->registers[Vy];
	}
	else if ((core->opcode/0x1000==8) && (core->opcode%0x10==1)){ // when 8xy1 set up Vx = Vx|Vy
		int Vx = (core->opcode%0x1000)/0x100;
		int Vy = (core->opcode%0x100)/0x10;
		core->registers[Vx]|=core->registers[Vy]; // same as core->registers[Vx] = core->registers[Vx]|core->registers[Vy]
	}
	else if ((core->opcode/0x1000==8) && (core->opcode%0x10==2)){ // when 8xy2 set up Vx = Vx&Vy
		int Vx = (core->opcode%0x1000)/0x100;
		int Vy = (core->opcode%0x100)/0x10;
		core->registers[Vx]&=core->registers[Vy]; // same as core->registers[Vx] = core->registers[Vx]&core->registers[Vy]
	}
	else if ((core->opcode/0x1000==8) && (core->opcode%0x10==3)){ // when 8xy3 set up Vx = Vx^Vy
		int Vx = (core->opcode%0x1000)/0x100;
		int Vy = (core->opcode%0x100)/0x10;
		core->registers[Vx]^=core->registers[Vy]; // same as core->registers[Vx] = core->registers[Vx]^core->registers[Vy]
	}
	else if ((core->opcode/0x1000==8) && (core->opcode%0x10==4)){ // when 8xy4 set up Vx = Vx+Vy and VF = carry out
		int Vx = (core->opcode%0x1000)/0x100;
		int Vy = (core->opcode%0x100)/0x10;
		int sum = core->registers[Vx]+core->registers[Vy];
		if (sum>0xFF) {
			core->registers[0xF] = 1;
		} else {
			core->registers[0xF] = 0;
		};
		core->registers[Vx] = sum%0x100;
	}
	else if ((core->opcode/0x1000==8) && (core->opcode%0x10==5)){ // when 8xy5 set up Vx = Vx-Vy and VF = 1 if Vx>Vy
		int Vx = (core->opcode%0x1000)/0x100;
		int Vy = (core->opcode%0x100)/0x10;
		if (core->registers[Vx]>core->registers[Vy]) {
			core->registers[0xF] = 1;
		} else {
			core->registers[0xF] = 0;
		};
		core->registers[Vx] = core->registers[Vx]-core->registers[Vy];
	}
	else if ((core->opcode/0x1000==8) && (core->opcode%0x10==6)){ // when 8xy6 make a right shift of one on Vx and VF = most significant bit of Vx
		int Vx = (core->opcode%0x1000)/0x100;
		core->registers[0xF] = (core->registers[Vx]&0b10000000)>>7;
		core->registers[Vx] >>= 1;
	}
	else if ((core->opcode/0x1000==8) && (core->opcode%0x10==7)){ // when 8xy7 set up Vx = Vy-Vx and VF = 1 if Vy>Vx
		int Vx = (core->opcode%0x1000)/0x100;
		int Vy = (core->opcode%0x100)/0x10;
		if (core->registers[Vy]>core->registers[Vx]) {
			core->registers[0xF] = 1;
		} else {
			core->registers[0xF] = 0;
		};
		core->registers[Vx] = core->registers[Vy]-core->registers[Vx];
	}
	else if ((core->opcode/0x1000==8) && (core->opcode%0x10==0xE)){ // when 8xyE make a left shift of one on Vx and VF = most significant bit of Vx
		int Vx = (core->opcode%0x1000)/0x100;
		core->registers[0xF] = (core->registers[Vx]&0b10000000)>>7;
		core->registers[Vx] <<= 1;
	}
	else if ((core->opcode/0x1000==9) && (core->opcode%0x10==0)){ // when 9xy0 skip next instruction if Vx != Vy
		int Vx = (core->opcode%0x1000)/0x100;
		int Vy = (core->opcode%0x100)/0x10;
		if (core->registers[Vx]!=core->registers[Vy]){
			core->pc += 2; // skip instruction is the same as increment pc by 2
		};
	}
	else if (core->opcode/0x1000==0xA){ // when Annn set up I to nnn
		int nnn = core->opcode%0x1000;
		core->index = nnn;
	}
	else if (core->opcode/0x1000==0xB){ // when Bnnn jump to nnn + V0
		int nnn = core->opcode%0x1000;
		core->pc = nnn + core->registers[0];
	}
	else if (core->opcode/0x1000==0xC){ // when Cxkk set up Vs = random & kk
		int Vx = (core->opcode%0x1000)/0x100;
		int kk = core->opcode%0x100;
		core->registers[Vx] = random_bytes() & kk;
	}
	else if (core->opcode/0x1000==0xD){ // when Dxyn draw sprite at (Vx,Vy) by 8 columns and n rows with the memory at the index
		int Vx = (core->opcode%0x1000)/0x100;
		int Vy = (core->opcode%0x100)/0x10;
		int n = core->opcode%0x10;
		core->registers[0xF] = 0;

		int x0 = core->registers[Vx]%width; // starting coords
		int y0 = core->registers[Vx]%height; // starting coords

		for(int i; i<n; i++) {
			uint8_t sprite_row = core->memory[core->index + i]; // current sprite row
			for(int j; j<8; j++){
				int pixel = (sprite_row >> j) & 1; // current pixel
				if (pixel){
					if (core->video[(x0 + j) + (y0 + i)*width]==0xFFFFFFFF){
						core->registers[0xF] = 1;
					};
					core->video[(x0 + j) + (y0 + i)*width] ^= 0xFFFFFFFF;
				};
			};
		};
	}
	else if ((core->opcode/0x1000==0xE) && (core->opcode%0x100==0x9E)){ // when Ex9E skip next instruction if the the key associate to Vx is pressed
		int Vx = (core->opcode%0x1000)/0x100;
		if (core->keypad[core->registers[Vx]]) {
			core->pc+=2;
		};
	}
	else if ((core->opcode/0x1000==0xE) && (core->opcode%0x100==0x9E)){ // when Ex9E skip next instruction if the the key associate to Vx is not pressed
		int Vx = (core->opcode%0x1000)/0x100;
		if (!core->keypad[core->registers[Vx]]) {
			core->pc+=2;
		};
	}
	else if ((core->opcode/0x1000==0xF) && (core->opcode%0x100==0x07)){ // when Fx07 set the register Vx to time delay value 
		int Vx = (core->opcode%0x1000)/0x100;
		core->registers[Vx] = core->delayTimer;
	}
	else if ((core->opcode/0x1000==0xF) && (core->opcode%0x100==0x0A)){ // when Fx0A wait a key press and them store it into Vx 
		int Vx = (core->opcode%0x1000)/0x100;
		bool flag = true;
		for(int i; i<16; i++){ // search if a key is pressed
			if (core->keypad[i]){
				core->registers[Vx] = i;
				flag = false;
				break;
			};
		};
		if (flag){
			core->pc -= 2; // This action is making the while, by going back one instruction
		};
	}
	else if ((core->opcode/0x1000==0xF) && (core->opcode%0x100==0x15)){ // when Fx07 set time delay value to register Vx
		int Vx = (core->opcode%0x1000)/0x100;
		core->delayTimer = core->registers[Vx];
	}
	else if ((core->opcode/0x1000==0xF) && (core->opcode%0x100==0x18)){ // when Fx07 set sound timer value to register Vx
		int Vx = (core->opcode%0x1000)/0x100;
		core->soundTimer = core->registers[Vx];
	}
	else if ((core->opcode/0x1000==0xF) && (core->opcode%0x100==0x1E)){ // when Fx1E I = I + Vx
		int Vx = (core->opcode%0x1000)/0x100;
		core->index += core->registers[Vx];
	}
	else if ((core->opcode/0x1000==0xF) && (core->opcode%0x100==0x29)){ // when Fx29 set up the value of I to the location of the sprite of the digit in Vx
		int Vx = (core->opcode%0x1000)/0x100;
		core->index = FONSET_START_ADDRESS + 5*core->registers[Vx];
	}
	else if ((core->opcode/0x1000==0xF) && (core->opcode%0x100==0x33)){ // when Fx33 set up the value of memory location I, I+1, I+2 to the BCD representation of the digit in Vx
		int Vx = (core->opcode%0x1000)/0x100;
		int value = core->registers[Vx];
		core->memory[core->index] = value/100;
		core->memory[core->index+1] = (value%100)/10;
		core->memory[core->index+2] = value%10;
	}
	else if ((core->opcode/0x1000==0xF) && (core->opcode%0x100==0x55)){ // when Fx55 stock the valeu of V0 to Vx in memory at location I
		int Vx = (core->opcode%0x1000)/0x100;
		for(int i; i<=Vx; i++){
			core->memory[core->index+i] = core->registers[i];
		};
	}
	else if ((core->opcode/0x1000==0xF) && (core->opcode%0x100==0x65)){ // when Fx65 stock the value of V0 to Vx from memory at location I
		int Vx = (core->opcode%0x1000)/0x100;
		for(int i; i<=Vx; i++){
			core->registers[i] = core->memory[core->index+i];
		};
	}

}

void cycle(chip8* core){
}

int main(){
	chip8* core = initialize_core();

	free_chip8(core); // free the core's data
	return 0;
};