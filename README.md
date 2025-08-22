APP written in C that implements Encryption and Decryption of files using RSA, TEA and AES 

In order to run the program we need to import the project into a text editor (originally CLion) and compile the source code into an executable.

Using a terminal, the command to run the program is the following:
./crypt_app -a (aes/tea/rsa) -e/-d (filename) -k (keyfilename) -o (outputname)

aes and tea use a different key file from rsa as they are completely different approaches

Commands used to generate dummy files for testing purposes:

(Get-FileHash "1mb_file.dat" -Algorithm SHA256).Hash -eq (Get-FileHash "1mb_d.dat" -Algorithm SHA256).Hash

(Get-FileHash "4gb_file.dat" -Algorithm SHA256).Hash -eq (Get-FileHash "4gb_d.dat" -Algorithm SHA256).Hash

(Get-FileHash "4gb_file.dat" -Algorithm SHA256).Hash -eq (Get-FileHash "4gb_d_tea.dat" -Algorithm SHA256).Hash

IMPORTANT: As AES and TEA are symmetrical approaches they are more efficient and support files up to 4GB, while RSA works with files at most 1MB large.
