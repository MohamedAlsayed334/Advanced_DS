# Advanced Data Structures — FCAI Assignments

Assignments for the **Advanced Data Structures** course at the
**Faculty of Computers and Artificial Intelligence (FCAI)**.

## Contents

| Path | What it is |
|---|---|
| `Btree/` | Assignment 1 — B-Tree implementation and its encoded submission `assign_1_20242268_20242266_20242272.bin` |
| `suffixArray/` | Assignment 2 — suffixArray implementation |
| `assign_encoder.cpp` | encoder: source file → `.bin`  file |
| `decode.cpp` | Decoder: `.bin` file → original source file |

## 1. Encode (source file → `.bin`)

Compile the encoder once (only needed the first time):

```bash
g++ -O2 -o encoder assign_encoder.cpp
```

Encode your file. Replace `1` with your assignment number, `3` with the
number of students, and list **all** student IDs:

```bash
./encoder Btree/Btree.cpp 1 3 20242268 20242266 20242272
```

This creates the submission file in the current folder:

```
assign_1_20242268_20242266_20242272.bin
```

## 2. Decode (`.bin` → source file)

Compile the decoder once (only needed the first time):

```bash
g++ -O2 -o decode decode.cpp
```

Decode any `.bin` file back to a `.cpp` file:

```bash
./decode assign_1_20242268_20242266_20242272.bin decoded.cpp
```

Output:

```
Decoded successfully to decoded.cpp
```

## 3. Verify (optional but recommended)

Check that decoding gives back the exact original file — no output from
`diff` means the files are identical:

```bash
diff Btree/Btree.cpp decoded.cpp
```

## 4. Re-encode again

You can encode the decoded file again and get the same `.bin` file:

```bash
./encoder decoded.cpp 1 3 20242268 20242266 20242272
```

## Quick reference (copy & paste)

```bash
# build both tools
g++ -O2 -o encoder assign_encoder.cpp
g++ -O2 -o decode decode.cpp

# encode:  ./encoder <file> <assignmentID> <numStudents> <IDs...>
./encoder Btree/Btree.cpp 1 3 20242268 20242266 20242272

# decode:  ./decode <input.bin> <output.cpp>
./decode assign_1_20242268_20242266_20242272.bin decoded.cpp

# verify the round-trip (prints nothing if OK)
diff Btree/Btree.cpp decoded.cpp
```
