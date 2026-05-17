# MP3 Tag Reader & Editor

## Overview
MP3 Tag Reader & Editor is a command-line based application developed in C that allows users to read and modify ID3 metadata tags in MP3 audio files.

The project supports viewing and editing common MP3 metadata such as:
- Title
- Artist
- Album
- Genre
- Year
- Comment

This project demonstrates low-level file handling, binary file processing, string manipulation, and command-line argument handling in C.

---

## Features

### MP3 Tag Reading
- View song title
- Display artist name
- Read album information
- Show genre and year
- Display comments stored in MP3 files

### MP3 Tag Editing
- Edit title
- Modify artist name
- Update album
- Change genre
- Edit year
- Update comments

### Additional Functionalities
- ID3 tag validation
- Error handling for invalid files
- User-friendly command-line interface
- Supports metadata editing without affecting audio content

---

## Technologies Used
- C Programming
- GCC Compiler
- Linux File Handling APIs
- ID3v2 Tag Processing

---

## Project Structure

```text
MP3-Tag-Reader-Editor/
│
├── main.c
├── view.c
├── edit.c
├── help.c
├── mp3reader.h
└── sample.mp3
```

---

## Compilation

```bash
gcc main.c view.c edit.c help.c -o mp3_tag
```

---

## Usage

### View MP3 Tags

```bash
./mp3_tag -v sample.mp3
```

### Edit Title

```bash
./mp3_tag -e -t "New Title" sample.mp3
```

### Edit Artist

```bash
./mp3_tag -e -a "Artist Name" sample.mp3
```

### Edit Album

```bash
./mp3_tag -e -A "Album Name" sample.mp3
```

### Edit Year

```bash
./mp3_tag -e -y "2026" sample.mp3
```

### Edit Genre

```bash
./mp3_tag -e -m "Pop" sample.mp3
```

---

## Sample Output

### Viewing MP3 Tags

```text
---- MP3 TAG DETAILS ----

Title  : Example Song
Artist : Example Artist
Album  : Demo Album
Year   : 2026
Genre  : Pop
```

### Editing Tags

```text
Tag Updated Successfully
```

---

## Concepts Used
- File I/O Operations
- Binary Data Processing
- MP3 Metadata Handling
- Command-Line Utilities
- Structured Programming in C

---

## Future Improvements
- GUI-based MP3 editor
- Batch editing support
- Playlist management
- Album art extraction
- Support for additional ID3 versions

---
