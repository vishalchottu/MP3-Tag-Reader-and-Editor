# MP3 Tag Reader and Editor

## Project Overview

MP3 Tag Reader and Editor is a C-based application developed to read, display, and modify metadata stored in MP3 files.

The application works with ID3 tags, which contain information such as song title, artist, album, year, genre, and comments. This project demonstrates low-level file handling and binary data manipulation using C programming.

## Features

- View MP3 file metadata
- Edit existing MP3 metadata
- Read ID3 tag information
- Modify individual tag fields
- Preserve MP3 audio data while editing metadata
- Validate MP3 files and user input
- Handle binary file operations using C

## Supported MP3 Tags

| Tag | Description |
|---|---|
| Title | Song title |
| Artist | Artist or singer name |
| Album | Album name |
| Year | Release year |
| Genre | Music genre |
| Comment | Additional information |

## How It Works

### 1. View MP3 Tags

The program opens the MP3 file in binary mode, reads the ID3 metadata, and displays the information.

**Command:**

```bash
./a.out -v song.mp3
```

**Sample Output:**

```text
Title   : Example Song
Artist  : Example Artist
Album   : Example Album
Year    : 2026
Genre   : Pop
Comment : Sample Comment
```

### 2. Edit MP3 Tags

The application allows users to modify specific metadata fields without changing the audio content.

**Example:**

```bash
./a.out -e -t "New Title" song.mp3
```

## Edit Options

| Option | Operation |
|---|---|
| `-t` | Edit Title |
| `-a` | Edit Artist |
| `-A` | Edit Album |
| `-y` | Edit Year |
| `-g` | Edit Genre |
| `-c` | Edit Comment |

*Note: Command-line options should match the actual implementation.*

## Technologies and Concepts Used

- C Programming
- File Handling
- Binary File Operations
- Structures
- Pointers
- String Manipulation
- Command-Line Arguments
- ID3 Metadata
- Bit and Byte Manipulation

## Project Structure

```text
MP3-Tag-Reader-and-Editor/
│
├── main.c
├── view.c
├── view.h
├── edit.c
├── edit.h
├── types.h
├── Makefile
└── sample.mp3
```

*Actual filenames may vary depending on the implementation.*

## Compilation

Using GCC:

```bash
gcc *.c -o mp3tag
```

Or using Makefile:

```bash
make
```

## Usage

**View MP3 Tags**

```bash
./mp3tag -v sample.mp3
```

**Edit Title**

```bash
./mp3tag -e -t "New Song Title" sample.mp3
```

**Edit Artist**

```bash
./mp3tag -e -a "New Artist" sample.mp3
```

**Edit Album**

```bash
./mp3tag -e -A "New Album" sample.mp3
```

## ID3 Tag Concept

ID3 tags store metadata in MP3 files. Some commonly used ID3v2 frame identifiers include:

| Frame ID | Information |
|---|---|
| TIT2 | Title |
| TPE1 | Artist |
| TALB | Album |
| TYER | Year (older ID3v2 versions) |
| TCON | Genre |
| COMM | Comment |

The application identifies metadata frames, reads their size and content, and displays or modifies the required information.

## Learning Outcomes

Through this project, I gained practical experience in:

- Reading and writing binary files in C
- Understanding MP3 and ID3 metadata structures
- Working with file pointers
- Manipulating bytes in binary files
- Using structures and pointers
- String handling
- Command-line argument processing
- Modular programming
- Input validation and error handling

## Applications

- Viewing MP3 metadata
- Updating song information
- Organizing music collections
- Understanding multimedia file formats
- Learning binary file processing

## Author

**Vishal**

