Project Title: A Minix Disk Program

Project Description:
This project is a simple C program that allows users to interact with a Minix filesystem. The program implements various functionalities such as mounting a Minix disk image, displaying superblock information, traversing directories, viewing file contents, and displaying zone contents in hexadecimal format. The project uses low-level system calls (open(), read(), lseek(), close()) to read the contents of a Minix disk image, rather than using higher-level file I/O functions.

The project provides a console interface where users can input commands to:

Mount and unmount Minix disk images.
Display superblock information.
List files in the root directory.
Display specific zone and file contents in hexadecimal format.

Student:
Parth Chaudhari CSUID: 2897283

Compilation Instructions:
Ensure you have GCC installed on your system.
Use the following command to compile the program:
			gcc -o Minix Minix.c

This will generate the executable Minix.
Execution Instructions:
To run the program, execute the following command in your terminal:
			./Minix

Sample Test Run:
Input:
Minix: help
Minix: minimount imagefile.img
Minix: showsuper
Minix: traverse
Minix: traverse -l
Minix: showzone 112
Minix: showfile Aloop1.jav
Minix: miniummount

Output:
Commands available in this Minix file system console:
help: Display this help message.
minimount [image file]: Mount a local Minix disk image.
miniumount: Unmount the currently mounted Minix disk.
showsuper: Display information about the superblock.
traverse [-l]: List files in the root directory with optional detailed information.
showzone [zone number]: Show content of a specific zone.
showfile [filename]: Show the content of a specific file in hexadecimal format.

Successfully mounted disk: imagefile.img

Superblock Information:
number of Inodes: 3424
number of Zones: 10240
number of Imap_blocks: 1
number of Zmap_blocks: 2
First data zone: 112
Log zone size: 0
Max file size: 268966912
Magic number: 0x138F
State: 0
Zones: 0.

Minix: traverse
.
..
A.cla
Aloop1.cla
Aloop1.jav
Aloop2.cla
Aloop2.jav
Aloop3.cla
Aloop3.jav
B.cla
Condit.cla
Condit.jav
D.cla
Demo.cla
Demo.jav
dir1
PolyTest.cla
PolyTest.jav
some.cla
some.java

Minix: traverse -l
drwxr-xr-x    3    640 Oct 14 2016 .
drwxr-xr-x    3    640 Oct 14 2016 ..
-rw-rw-r--    1    670 Sep 20 2012 A.cla
-rw-r--r--    1    763 Dec 14 2010 Aloop1.cla
-rw-r--r--    1    333 Dec 14 2010 Aloop1.jav
-rw-r--r--    1    786 Dec 14 2010 Aloop2.cla
-rw-r--r--    1    404 Dec 14 2010 Aloop2.jav
-rw-r--r--    1    786 Dec 14 2010 Aloop3.cla
-rw-r--r--    1    408 Dec 14 2010 Aloop3.jav
-rw-rw-r--    1    358 Sep 20 2012 B.cla
-rw-r--r--    1   1067 Dec 14 2010 Condit.cla
-rw-r--r--    1    444 Dec 14 2010 Condit.jav
-rw-rw-r--    1    508 Sep 20 2012 D.cla
-rw-r--r--    1    967 Dec 14 2010 Demo.cla
-rw-r--r--    1    648 Dec 14 2010 Demo.jav
drwx------    3    128 Oct 27 2014 dir1
-rw-rw-r--    1    630 Sep 20 2012 PolyTest.cla
-rw-rw-r--    1   1063 Sep 20 2012 PolyTest.jav
-rw-r--r--    1    226 Dec 14 2010 some.cla
-rw-r--r--    1    278 Dec 14 2010 some.java

Minix: showzone 112
Zone 112 content:
................
................
................
................
..A.cla.........
................
..Aloop1.cla....
................
..Aloop1.jav....
................
..Aloop2.cla....
................
..Aloop2.jav....
................
..Aloop3.cla....
................
..Aloop3.jav....
................
..B.cla.........
................
..Condit.cla....
................
..Condit.jav....
................
..D.cla.........
................
..Demo.cla......
................
..Demo.jav......
................
..dir1..........
................
..PolyTest.cla..
................
..PolyTest.jav..
................
..some.cla......
................
..some.java.....
................
................
................
................
................
................
................
................
................
................
................
................
................
................
................
................
................
................
................
................
................
................
................
................
................

Minix: showfile Aloop1.jav
File content in hex:
70 75 62 6c 69 63 20 63 6c 61 73 73 20 41 6c 6f 
6f 70 31 20 7b 0a 20 20 20 20 70 75 62 6c 69 63 
20 73 74 61 74 69 63 20 76 6f 69 64 20 6d 61 69 
6e 28 53 74 72 69 6e 67 5b 5d 20 61 72 67 73 29 
20 7b 0a 09 0a 09 53 74 72 69 6e 67 5b 5d 20 72 
61 6e 6b 20 3d 20 7b 22 44 45 55 43 45 22 2c 20 
22 54 48 52 45 45 22 2c 20 22 46 4f 55 52 22 2c 
20 22 46 49 56 45 22 2c 20 22 53 49 58 22 2c 20 
22 53 45 56 45 4e 22 2c 0a 09 09 09 20 22 45 49 
47 48 54 22 2c 20 22 4e 49 4e 45 22 2c 20 22 54 
45 4e 22 2c 20 22 4a 41 43 4b 22 2c 20 22 51 55 
45 45 4e 22 2c 20 22 4b 49 4e 47 22 2c 20 22 41 
43 45 22 7d 3b 0a 09 0a 09 69 6e 74 20 69 20 3d 
20 30 3b 0a 09 69 6e 74 20 63 6f 75 6e 74 65 72 
20 3d 20 30 3b 0a 09 77 68 69 6c 65 20 28 21 72 
61 6e 6b 5b 69 5d 2e 65 71 75 61 6c 73 28 22 53 
49 58 22 29 29 20 7b 0a 09 20 20 20 20 69 2b 2b 
3b 0a 09 20 20 20 20 63 6f 75 6e 74 65 72 2b 2b 
3b 0a 09 7d 0a 09 53 79 73 74 65 6d 2e 6f 75 74 
2e 70 72 69 6e 74 6c 6e 28 63 6f 75 6e 74 65 72 
29 3b 0a 0a 20 20 20 20 7d 0a 7d 0a 0a 00 00 00 
00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 
00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 
00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 
00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 
00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 
00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 
00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 
00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 
00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 
00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 
00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 
00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 
00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 
00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 
00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 
00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 
00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 
00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 
00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 
00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 
00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 
00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 
00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 
00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 
00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 
00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 
00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 
00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 
00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 
00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 
00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 
00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 
00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 
00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 
00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 
00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 
00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 
00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 
00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 
00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 
00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 
00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 
00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 

Minix: miniumount imagefile.img
Disk successfully unmounted.
