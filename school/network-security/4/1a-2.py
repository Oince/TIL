from Crypto.PublicKey import RSA
from Crypto.Cipher import PKCS1_OAEP
import base64

passPhrase = input('input passphrase: ')

with open('Alice_private.pem', 'rb') as f1:
	priKeyPEM = f1.read()
	keyPair = RSA.importKey(priKeyPEM, passphrase=passPhrase)

with open('Enc.txt', 'rb') as f2:
	enc = f2.read()
	decryptor = PKCS1_OAEP.new(keyPair)
	decrypted = decryptor.decrypt(enc)
	print(decrypted)
