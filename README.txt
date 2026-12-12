mmeta
=====

a simple stupid ID3 frame metadata reader written in C

could:
	1. print each metadata frame's infomation
	2. output cover image into file

(now just partly compatible with ID3v2.3.0 / ID3v2.4.0)


Complie
=======

$ cc mmeta.c -o mmeta


Run
===

$ ./mmeta [file]


Dev TODO
========

- add cmdline options to:
	enable/disable img output
	control which infomation gonna to print
- enable support more cover file format
- automatic change output filename's extension
- organize error infomations
- auto detect metadata encoding
