from Crypto.PublicKey import RSA
from Crypto.Cipher import PKCS1_OAEP
import base64

keyPair = RSA.generate(2048)
priKeyPEM = keyPair.export_key(passphrase="1234")

pubKey = keyPair.publickey()
pubKeyPEM = pubKey.export_key()

with open("Alice_private.pem", "wb") as f1:
	f1.write(priKeyPEM)

with open("Alice_public.pem", "wb") as f2:
	f2.write(pubKeyPEM)
