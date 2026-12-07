from Crypto.PublicKey import RSA
from Crypto.Signature import PKCS1_PSS
from Crypto.Hash import SHA
from Crypto.Util.asn1 import *
import base64
from binascii import hexlify

key = RSA.generate(2048)

pubKey = key.publickey()
pubKeyDER = pubKey.export_key(format='DER')

with open('public.der', 'wb') as f1:
	f1.write(pubKeyDER)	

with open('1.txt', 'rb') as f2:
	msg = f2.read()
	
h = SHA.new()
h.update(msg)
signer = PKCS1_PSS.new(key)
sig = signer.sign(h)

with open('sig.txt', 'wb') as f3:
	f3.write(base64.b64encode(sig))
