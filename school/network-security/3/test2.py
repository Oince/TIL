from Crypto.Hash import HMAC
h=HMAC.new(b'password')
h.update(b'First')
print(h.digest())
print(h.hexdigest())
