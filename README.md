# Chip-8-emulator
The objective of this project is to make an emulator of a chip8 in C

## Dependencies 
For the graphical part you should install raylib packet

## Compile the emulator 
For compiling the emulator you must use the command ```gcc main.c -o chip8 $(pkg-config --cflags --libs raylib)```

## Run the emulator
For running a ROM in the emulator you must use the command ```./chip8 "ROM.ch8" FPS```

The ROM files are saved in the folder _/ROM_ . So if you want to add a ROM you must put it here. 

Thus for example if you want to run the ROM of Space Invader at 120 FPS you must use the command ```./chip8 "Space_Invaders.ch8" 120```

I advice you to use wether 60 or 120 FPS.

## Keys

Keys which are used for this emulator are

|||||
| :-: | :-: | :-: | :-: |
| 1 | 2 | 3 | 4 |
| A | Z | E | R |  
| Q | S | D | F |
| W | X | C | V | 


## ROM

In the ROM that are already saved, some is for the test of the emulator 

| Testeur     | Jeux           | 
| :---------: |:--------------:|
| corax       | br8kout        |
| ibm-logo    | flags          |  
| keypad      | keleidoscope   |
| quirks      | pong           | 
| test_opcode | rocket launch. |  
|             | snake          | 
|             | space invaders | 


## Results

IBM logo
![IBM logo](images/ibm.png)

ROM of test
![ROM of test](images/menu.png)

Menu of Space Invaders
![Menu of Space Invaders](images/space_invaders.png)

Game of Space Invaders
![Game of Space Invaders](images/space_invaders_game.png)