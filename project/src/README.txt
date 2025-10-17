This is my encryption and decryption program. I have an example text files for you to check out; How it works I compile my code with this " g++ main.cpp encryption.cpp key.cpp -o main -std=c++17 -lstdc++fs " and run it with " ./main " This program works by taking in a txt file so my example.txt and encrypting it and then outputs a encrypted file (you can decrypt that file too) 

What I added, In version one it was all about adding the functionality so it would take my txt and perfrom a caesar cipher (which changes the letters by X amount of places) and out put a encrypted file, this worked but wasnt that deep. 

I added a key at the start, this key is randomly generated but has rules to make it work. The main part of this key is that it needs an il in it, if this key doesnt have il it will not be able to decrypt it. Another rule is that w cannot be after il. I added this because it prevents people from typing in random letter and then decrypting it. I made it more confusing to look at.

My next objective: is to generate random ciphers using the key, instead of always having the letters get moved by 3 spaces it can be anything I want

How to use it:
run the code: it will prompt you for a file
type in your file this could be anything but it needs to be a .txt in the directory play around with this. Type in random strings type int random words.
Next it will ask to encrypt it or decrypt it e or d choose one
the file will be out-putted in the same file strutcture, you can then open this and see it
if you want to take the encrypted file and decrypt it just type in the encrypted file in

Note: when you encrypt a file a generated key will show, now when you go in the encrypted file the key will be different this is because when the key gets generated the caesar cipher will also get applied to it 

Wrapping up: This has taken me so long but I am very happy with the results, if you have any questions please let me know