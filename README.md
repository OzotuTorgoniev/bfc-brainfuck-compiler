# BFC (BrainFuckCompiler)

A simple Brainfuck compiler written in C that translates Brainfuck source code into x86_64 Assembly, assembles it with NASM, links it with LD, and produces native Linux executables.

## Features

- Brainfuck → native executable compilation
- Supports all Brainfuck instructions:
  - `>`
  - `<`
  - `+`
  - `-`
  - `.`
  - `,`
  - `[`
  - `]`
- Run-length optimization:
  - `+++++` → single `add`
  - `>>>>` → single pointer increment
- Comment support using `;`
- Automatic assembly and linking
- Automatic cleanup of temporary files
- Native ELF executable output
- No interpreter involved at runtime

---

## Requirements

### Linux

The compiler currently targets Linux x86_64 systems.

Required tools:

```bash
gcc
nasm
ld
make
```

## Installation on Debian/Ubuntu

Install the required dependencies:

```bash
sudo apt install gcc nasm binutils make
```

---

## Building

Clone the repository:

```bash
git clone https://github.com/OzotuTorgoniev/bfc-brainfuck-compiler
cd bfc-brainfuck-compiler
```

Build the project:

```bash
make
```

The compiler executable will be generated at:

```text
dist/bfc
```

---

## Installation

Run:

```bash
chmod +x install.sh
./install.sh
```

The installer will:

1. Build the project
2. Install `bfc` into `/usr/local/bin`
3. Make it available system-wide

Verify the installation:

```bash
which bfc
```

Expected output:

```text
/usr/local/bin/bfc
```

---

## Usage

Compile a Brainfuck program:

```bash
bfc program.bf output
```

Example:

```bash
bfc hello.bf hello
```

Run the generated executable:

```bash
./hello
```

---

## Example

### hello.bf

```bf
++++++++++[>+++++++>++++++++++>+++>+<<<<-]
>++.>+.+++++++..+++.>++.<<+++++++++++++++.>.+++.------.--------.>+.>.
```

Compile:

```bash
bfc hello.bf hello
```

Execute:

```bash
./hello
```

Output:

```text
Hello World!
```

---

## Comments

Brainfuck does not officially define comments.

This compiler adds support for comments using `;`.

Everything after `;` until the end of the line is ignored.

Example:

```bf
+++++ ; increment current cell
>++++ ; move right and increment
; entire line comment
```

---

## Project Structure

```text
brainfuck-compiler/
├── docs/
├── examples/
├── include/
├── src/
├── build/
├── dist/
├── Makefile
└── install.sh
```

---

## Examples Directory

Example programs are available in:

```text
examples/
```

Suggested examples:

```text
hello.bf
hello2.bf
loop_clear.bf
move_test.bf
add.bf
```

---

## How It Works

Compilation pipeline:

```text
Brainfuck Source
       │
       ▼
 Lexer / Parser
       │
       ▼
 Code Generator
       │
       ▼
 x86_64 Assembly
       │
       ▼
     NASM
       │
       ▼
   Object File
       │
       ▼
      LD
       │
       ▼
 Native ELF Executable
```

---

## Optimizations

Current optimizations:

### Instruction Merging

```bf
+++++
```

becomes:

```asm
add byte [r13], 5
```

### Pointer Movement Merging

```bf
>>>>>
```

becomes:

```asm
add r13, 5
```

---

## Limitations

Current version:

- Linux x86_64 only
- Requires NASM and LD
- No tape bounds checking
- No advanced optimization passes
- No intermediate representation (IR)
- No JIT compilation

---

## Future Improvements

Possible future features:

- Intermediate Representation (IR)
- Dead code elimination
- Cell-zero optimization (`[-]`)
- ELF generation without NASM/LD
- Additional optimization passes
- Debug mode
- Compiler warnings and diagnostics

---

## About Brainfuck

Brainfuck is an esoteric programming language created by **Urban Müller** in **1993**.

Despite having only eight commands, it is Turing complete and capable of expressing any computable algorithm.

Its minimalist design makes it a popular language for learning about:

- Compilers
- Interpreters
- Memory models
- Low-level programming
- Code generation

---

## License

This project is released under the **MIT License**.

Feel free to modify, distribute, and improve it.

---

Made for learning, experimentation, and compiler development.
