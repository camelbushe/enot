# The Enot Programming Language
<img src="images/enot-logo-full-dark.svg" alt="Enot logo" width="240px" height="120">

This repository is dedicated to my programming language, Enot. Here you can find the source code for the runtime environment as well as the web playground.

Enot is a programming language that compiles to bytecode for its own custom virtual machine.

> This language is not designed for backward compatibility. Future updates may introduce breaking changes that are completely incompatible with the current version.

- [The Enot Programming Language](#the-enot-programming-language)
  - [Playground](#playground)
    - [Building](#building)
  - [Building](#building-1)
  - [Quick Start](#quick-start)
  - [Command-Line Arguments](#command-line-arguments)
    - [Positional Arguments](#positional-arguments)
    - [Options and Flags](#options-and-flags)
  - [Source File Extension](#source-file-extension)
  - [Language Syntax](#language-syntax)
    - [Data Types](#data-types)
    - [Literals](#literals)
    - [Type Conversion Rules](#type-conversion-rules)
    - [Comments](#comments)
    - [Block Statement](#block-statement)
    - [echo Statement](#echo-statement)
  - [Constants](#constants)
    - [constant Statement](#constant-statement)
  - [Variables](#variables)
    - [variable Statement](#variable-statement)
    - [Assignment Statement](#assignment-statement)
  - [Operators](#operators)
    - [Unary Operators](#unary-operators)
    - [Binary Operators](#binary-operators)
    - [Operator Precedence](#operator-precedence)
  - [if Statement](#if-statement)
  - [Loops](#loops)
    - [while Statement](#while-statement)
    - [for Statement](#for-statement)
    - [repeat Statement](#repeat-statement)
    - [break Statement](#break-statement)
    - [continue Statement](#continue-statement)
    - [Named Loops](#named-loops)


## Playground
The `playground` directory contains the source code for the web playground, allowing you to run Enot source code directly in your browser.

![Editor](images/playground-editor.png)
![Cli input](images/playground-cli-arguments.png)

The playground is also available online: [Playground Link](https://camelbushe.github.io/enot/)

### Building
Please note that before running the playground, you need to build the `.js` and `.wasm` runtime files.

To build them, run the following commands:
```bash
emcmake cmake -B build-wasm
cmake --build build-wasm
```

To install the compiled files into the `playground` directory:
```bash
cmake --install build-wasm
```

## Building
To build the native version of the runtime environment, run:
```bash
cmake -S . -B build
cmake --build build
```

## Quick Start
To compile and run your source code, simply pass the path to the source file:
```bash
./enot index.enot
```

## Command-Line Arguments
### Positional Arguments
Signature:
```text
<path>
```

| Name | Type | Description |
| :--- | :--- | :--- |
| `path` | String | Path to the source code file |

### Options and Flags
Signature:
```text
<name>=<value>
```
- `name` - Option name or alias
- `value` - Option value

For flags, explicitly specifying `true` is optional. Providing just `name` is sufficient.

| Name | Alias | Type | Description |
| :--- | :--- | :--- | :--- |
| `--verbose` | `-v`, `-n` | Boolean | Displays all informational output regarding execution. Does not affect the display of errors and warnings |
| `--show-execution` | `-se` | Boolean | Displays bytecode execution details. Significantly impacts performance |
| `--before-context` | `-b` | Non-negative integer | Specifies the number of source code lines to print before a line containing an error or warning |
| `--warn-as-error` | `-we` | Boolean | Treats source code warnings as errors |

## Source File Extension
The runtime environment only accepts source files with the `.enot` extension; any other extension will result in an error.

## Language Syntax
### Data Types
The language supports the following data types:
- `number` - Real number.
- `string` - String (sequence of characters).
- `boolean` - Boolean values `true` or `false`.

### Literals
The language supports the following literals:

| Name | Type | Description | Examples |
| :--- | :--- | :--- | :--- |
| Numeric | `number` | Written as non-negative integers or floating-point numbers using a dot as the decimal separator. Note that `-` in `-1` is not part of the literal, but a unary operator. | `0`, `42`, `3.14` |
| String | `string` | Written as a sequence of characters enclosed in `"`. | `"Hello"`, `""` |
| Boolean | `boolean` | Written using the keywords `true` or `false`. | `true`, `false` |

### Type Conversion Rules
| Source Type | Target Type | Conversion Rule |
| :--- | :--- | :--- |
| `number` | `string` | Returns the string representation of the number. |
| `number` | `boolean` | `0` converts to `false`; any non-zero value converts to `true`. |
| `string` | `number` | Returns the numeric value represented by the string. If the string is not a valid number, returns `0`. |
| `string` | `boolean` | `"false"` and `""` convert to `false`; everything else converts to `true`. |
| `boolean` | `number` | `false` converts to `0`; `true` converts to `1`. |
| `boolean` | `string` | `false` converts to `"false"`; `true` converts to `"true"`. |


### Comments
Signature:
```text
//
```
Everything after `//` up to the end of the line is ignored and does not affect the source code.

### Block Statement
Signature:
```text
{ [<construction 1> <construction 2> <construction N>] }
```
- `construction` - Expression or statement

Creates a new scope level that remains active from the start of the block's execution until its end.

### echo Statement
Signature:
```text
echo <value>;
```
- `value` - An expression evaluating to one of the following types: `number`, `string`, `boolean`.

Outputs the evaluated value of `value` to standard output.

## Constants
### constant Statement
Signature:
```text
[constant] <identifier>: <type> := <value>;
```
- `identifier` - Identifier
- `type` - Data type matching the type of `value`
- `value` - Expression

Declares a constant named `identifier` with type `type` and value `value`.

## Variables
### variable Statement
Signature:
```text
variable <identifier>: <type> := <value>;
```
- `identifier` - Identifier
- `type` - Data type matching the type of `value`
- `value` - Expression

Declares a variable named `identifier` with type `type` and value `value`.

### Assignment Statement
Signature:
```text
<identifier> := <value>;
```
- `identifier` - Variable identifier
- `value` - Expression. Its type must match the type of the variable referenced by `identifier`

Assigns the value of `value` to the variable referenced by `identifier`.

## Operators
Note that the same operator can perform different operations depending on its operand types. Also note that some operators accept a data type rather than an expression as an operand.
### Unary Operators
| Operator | Description | Operand | Return Type |
| :--- | :--- | :--- | :--- |
| `-` | Multiplies by -1 | Expression of type `number` | `number` |
| `not` | Performs logical NOT | Expression of type `boolean` | `boolean` |

### Binary Operators
| Operator | Description | Left Operand | Right Operand | Return Type |
| :--- | :--- | :--- | :--- | :--- |
| `+` | Performs algebraic addition | Expression of type `number` | Expression of type `number` | `number` |
| `+` | Performs string concatenation | Expression of type `string` | Expression of type `string` | `string` |
| `*` | Performs algebraic multiplication | Expression of type `number` | Expression of type `number` | `number` |
| `*` | Repeats the string from the left operand a number of times equal to the integer part of the right operand. Returns `""` if the right operand is less than `1`. | Expression of type `string` | Expression of type `number` | `string` |
| `/` | Divides the left operand by the right operand | Expression of type `number` | Expression of type `number` | `number` |
| `^` | Raises the left operand to the power of the right operand | Expression of type `number` | Expression of type `number` | `number` |
| `>` | Checks if the left operand is strictly greater than the right operand (`true` if so, `false` otherwise) | Expression of type `number` | Expression of type `number` | `boolean` |
| `<` | Checks if the left operand is strictly less than the right operand (`true` if so, `false` otherwise) | Expression of type `number` | Expression of type `number` | `boolean` |
| `>=` | Checks if the left operand is greater than or equal to the right operand (`true` if so, `false` otherwise) | Expression of type `number` | Expression of type `number` | `boolean` |
| `<=` | Checks if the left operand is less than or equal to the right operand (`true` if so, `false` otherwise) | Expression of type `number` | Expression of type `number` | `boolean` |
| `is` | Checks if the operands are identical (`true` if so, `false` otherwise) | Expression of any type | Expression of any type | `boolean` |
| `!=` | Checks if the operands are identical (`false` if so, `true` otherwise) | Expression of any type | Expression of any type | `boolean` |
| `and` | Performs logical AND | Expression of type `boolean` | Expression of type `boolean` | `boolean` |
| `or` | Performs logical OR | Expression of type `boolean` | Expression of type `boolean` | `boolean` |
| `->` | Performs implication | Expression of type `boolean` | Expression of type `boolean` | `boolean` |
| `to` | Converts the left operand to the type specified by the right operand according to the type conversion rules. Causes a compile-time error if conversion is not possible | Expression of any type | Data type | Type matching the right operand |
| `trust` | Forces the compiler to "assume" that the left operand has the type specified by the right operand and returns the left operand. ***Strongly discouraged as it leads to undefined behavior in most cases; added as a joke feature*** | Expression of any type | Data type | Type matching the right operand |

### Operator Precedence
1. `to`, `trust`
2. `-`, `not`
3. `^`
4. `*`, `/`
5. `is`, `!=`, `>`, `<`, `>=`, `<=`
6. `and`, `or`, `->`
7. `+`, `-`

Any expression enclosed in `()` has the highest precedence.

## if Statement
Signature:
```text
if (<condition>) <body> [else <else body>]
```
- `condition` - Expression of type `boolean`
- `body` - Statement or expression
- `else body` - Statement or expression

If `condition` evaluates to `true`, `body` is executed. If `condition` evaluates to `false`, `else body` is executed.

## Loops
The language provides several loop statements, described below.
### while Statement
Signature:
```text
while (<condition>) <body> [else <else body>]
```
- `condition` - Expression of type `boolean`
- `body` - Statement or expression
- `else body` - Statement or expression

If `condition` evaluates to `true`, `body` is executed. After each execution of `body`, `condition` is re-evaluated. If `body` never executes, `else body` is executed.

### for Statement
Signature:
```text
for (<initialization>; <condition>; <afterthought>) <body> [else <else body>]
```
- `initialization` - Variable declaration statement
- `condition` - Expression of type `boolean`
- `afterthought` - Assignment statement
- `body` - Statement or expression
- `else body` - Statement or expression

First, the `for` statement creates a new scope level that remains active until the statement finishes executing. This means any declarations inside the `for` statement (in `initialization`, `body`, or `else body`) are inaccessible outside of it.

Next, `initialization` is executed, followed by `condition`. If `condition` evaluates to `true`, `body` is executed. After `body` executes, `afterthought` is evaluated first, followed by `condition`. If `body` never executes, `else body` is executed.

### repeat Statement
Signature:
```text
repeat (<iterations>) <body> [else <else body>]
```
- `iterations` - Expression of type `number` that must evaluate to an integer
- `body` - Statement or expression
- `else body` - Statement or expression

Executes `body` the number of times returned by `iterations`. If `body` never executes, `else body` is executed.

> This loop can be thought of as syntactic sugar over a `while` loop. Under the hood, the compiler generates a hidden counter variable that increments after each execution of `body` and is checked against the result of `iterations`. This means `iterations` can be any numeric expression.

### break Statement
Signature:
```text
break [<identifier>];
```
- `identifier` - Identifier

If `identifier` is specified, exits the enclosing loop matching that identifier; otherwise, exits the nearest enclosing loop.

### continue Statement
Signature:
```text
continue [<identifier>];
```
- `identifier` - Identifier

If `identifier` is specified, jumps to the next iteration of the enclosing loop matching that identifier; otherwise, jumps to the next iteration of the nearest enclosing loop.

### Named Loops
Signature:
```text
named <identifier> <loop>
```
- `identifier` - Identifier that does not collide with any enclosing loop identifiers
- `loop` - Loop statement

Assigns the label `identifier` to the loop `loop`.
