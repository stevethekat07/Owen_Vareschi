For this phase I added more ways to encrypt my files so as a refresh they way it worked last time, is by generating a key and using that key to pefrom a ceasar cipher. Now I updated it the key is more useful. It now works by using one of 3 set rules (they are always the same these rule) detemin how many spots to shift.
I also used map instead of hard coding a switch statement

a massive stuggle for this was that I codded it to also shift the key this was fine for the previous assignment. But now that i had mulptile rules it wasnt able to read the key(because it was shifted) this bug took me forever to find because it produced an output but not the right one. I since made it so only the file gets shifted not the key

as a reminder: run the code type in any file and use e or d to encrypt or decrypt it

there is a bug with how the rules work because you can decrypt a non encrypted file will have to look into that

heres my valgaurd test

==17491== Memcheck, a memory error detector
==17491== Copyright (C) 2002-2017, and GNU GPL'd, by Julian Seward et al.
==17491== Using Valgrind-3.18.1 and LibVEX; rerun with -h for copyright info
==17491== Command: ./encrypt_program
==17491== 
Enter the filename (example: sample.txt): main.cpp
Encrypt (e) or Decrypt (d): e
Rule used: 2 with shift 5
Encryption completed successfully.
==17491== 
==17491== HEAP SUMMARY:
==17491==     in use at exit: 0 bytes in 0 blocks
==17491==   total heap usage: 19 allocs, 19 frees, 97,217 bytes allocated
==17491== 
==17491== All heap blocks were freed -- no leaks are possible
==17491== 
==17491== For lists of detected and suppressed errors, rerun with: -s
==17491== ERROR SUMMARY: 0 errors from 0 contexts (suppressed: 0 from 0)
//