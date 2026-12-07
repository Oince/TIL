from Crypto.PublicKey import RSA
from Crypto.Cipher import PKCS1_OAEP
import base64

with open('Alice_public.pem', 'rb') as f1:
	pubKeyPEM = f1.read()
	pubKey = RSA.importKey(pubKeyPEM)

with open('1.txt', 'rb') as f2:
	msg = f2.read()
	encryptor = PKCS1_OAEP.new(pubKey)
	encrypted = encryptor.encrypt(msg)

with open('Enc.txt', 'wb') as f3: 
	f3.write(encrypted)
	
