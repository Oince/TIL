from Crypto.PublicKey import RSA
from Crypto.Signature import PKCS1_PSS
from Crypto.Hash import SHA
import base64


with open('public.der', 'rb') as f1:
	pubKeyDER = f1.read()
	pubKey = RSA.importKey(pubKeyDER)

with open('1.txt', 'rb') as f2:
	msg = f2.read()

with open('sig.txt', 'rb') as f3:
	sigBase64 = f3.read()
	sig = base64.b64decode(sigBase64)


h = SHA.new()
h.update(msg)

verifier = PKCS1_PSS.new(pubKey)
if verifier.verify(h, sig):
	print('verified')
else:
	print('not verified')

