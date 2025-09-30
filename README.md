# 🐰 Easter Bunny King Election - Operating Systems Project

A C program that demonstrates key Operating Systems concepts including **process management**, **inter-process communication (IPC)**, **signals**, and **file I/O**. This project simulates an Easter bunny management system where bunnies compete to become the "Easter Bunny King" based on the number of red eggs they collect.

## 📋 Project Overview

This program implements a bunny management system with two main components:
1. **Basic CRUD Operations** - Add, view, edit, and remove bunnies from the system
2. **Advanced Process Management** - Simulate Easter Monday watering with parent-child processes, pipes, and signals

## 🎯 Operating Systems Concepts Demonstrated

### 1. **Process Management**
- **Fork()** - Creates child processes for the watering simulation
- **Process Synchronization** - Parent process waits for child completion using `wait()`
- **Process Hierarchy** - Parent (Chief Bunny) and Child (Watering Bunny) relationship

### 2. **Inter-Process Communication (IPC)**
- **Pipes** - Anonymous pipes for communication between parent and child processes
- **Data Transfer** - Child sends egg counts to parent through pipe

### 3. **Signal Handling**
- **SIGUSR1** - Custom signal sent from child to parent process
- **Signal Handlers** - Parent process registers signal handler function

### 4. **File I/O Operations**
- **Persistent Storage** - Bunny data stored in `bunnies.txt` file
- **File Parsing** - Custom delimiter-based file format parsing
- **Data Integrity** - Consistent read/write operations

## 🚀 Features

### Basic Operations
- **Add New Bunny** - Register bunnies with name and watering poem
- **View All Bunnies** - Display all registered bunnies and their egg counts
- **Edit Bunny Info** - Modify bunny names and poems
- **Remove Bunny** - Delete bunnies from the system
- **Add Red Eggs** - Manually increase egg counts for specific bunnies
- **Show Winner** - Display the current Easter Bunny King (bunny with most eggs)

### Advanced Process Simulation
- **Easter Monday Watering** - Multi-process simulation where:
  - Child process recites each bunny's poem and generates random egg counts
  - Parent process receives egg counts via pipe communication
  - Signal communication between processes
  - Automatic winner determination after watering completion

## 🛠️ Technical Implementation

### Data Structure
```c
typedef struct {
    char name[MAX_NAME];     // Bunny name (max 128 chars)
    char poem[MAX_POEM];     // Watering poem (max 256 chars)
    int eggs;                // Red egg count
} Bunny;
```

### File Format
Data is stored in pipe-delimited format:
```
BunnyName|WateringPoem|EggCount
```

### Process Flow (Watering Simulation)
1. Parent creates pipe for communication
2. Parent registers signal handler for SIGUSR1
3. Fork creates child process
4. Child signals parent and begins watering simulation
5. Child recites poems and generates random eggs (1-20 per bunny)
6. Child sends egg counts to parent via pipe
7. Parent receives data and updates bunny records
8. Parent waits for child completion and determines winner

## 📦 Installation & Usage

### Prerequisites
- **GCC Compiler**
- **Linux/Unix Environment** (required for process management features)

### Compilation
```bash
gcc Second_Homework.c -o easter_bunny
```

### Execution
```bash
./easter_bunny
```

## 🎮 Usage Examples

### Basic Usage
1. Start the program and select option 1 to add bunnies
2. Enter bunny names and watering poems
3. Use option 7 to run the Easter Monday watering simulation
4. Watch as processes communicate and determine the winner

### Sample Session
```
_Easter Bunny King Election_
1. Add New Bunny
2. View Registered Bunnies
3. Edit Bunny Info
4. Remove Bunny
5. Add Red Eggs
6. Show Easter Bunny King
7. Start Easter Monday Watering
0. Exit
Choose an option: 7

[Chief Bunny] Received signal from child process.

[Watering Bunny] Fluffy says: Roses are red, violets are blue
[Watering Bunny] Received 15 red eggs.

[Watering Bunny] Hoppy says: Spring has come, time to play
[Watering Bunny] Received 8 red eggs.

Easter Bunny King:
Name: Fluffy
Poem: Roses are red, violets are blue
Eggs: 15
```

## 🏗️ Project Structure

```
Operating-Systems-Project/
├── Second_Homework.c           # Main source code
├── bunnies.txt                 # Data storage file
├── code running instruction.txt # Compilation instructions
├── .gitignore                  # Git ignore file
└── README.md                   # This file
```

## 🎓 Educational Value

This project serves as an excellent demonstration of:
- **System Programming** concepts in C
- **Process synchronization** and communication
- **Signal handling** mechanisms
- **File I/O** operations
- **Memory management** in C
- **Error handling** best practices

## 🔧 System Requirements

- **Operating System**: Linux/Unix (required for fork(), signals, pipes)
- **Compiler**: GCC or compatible C compiler
- **Memory**: Supports up to 128 bunnies simultaneously
- **Storage**: Minimal disk space for bunny data file

## 📚 Course Context

This project was developed as part of the **Operating Systems** course at **ELTE University** (4th Semester). It demonstrates practical implementation of theoretical OS concepts covered in the curriculum.

## 🐛 Error Handling

The program includes comprehensive error handling for:
- File operation failures
- Invalid user input
- Process creation errors
- Memory allocation issues
- Signal handling failures

## 📝 Notes

- The program uses POSIX system calls, making it Linux/Unix specific
- Random number generation is seeded with time and process ID for unique results
- File operations are atomic to prevent data corruption
- Memory-efficient design with fixed-size arrays and proper cleanup

---

**Author**: Achi-199  
**Course**: Operating Systems - ELTE University  
**Semester**: 4th Semester  
**Language**: C  
**Platform**: Linux/Unix