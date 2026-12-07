from Crypto.Hash import SHA512

hash_obj = SHA512.new(data=b'First')
hash_obj.update(b'Second')
print(hash_obj.digest())
print(hash_obj.hexdigest())
