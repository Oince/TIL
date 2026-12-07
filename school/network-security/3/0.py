from Crypto.Hash import SHA384
from bitstring import BitArray


for i in range (7000000) :
#	i = 6372157
	b= i.to_bytes(5, 'big')
	h=SHA384.new(b) 
	hash=h.digest()

	c=BitArray( hash)
	
	if hash[0:3] == bytes(3) :	
		c=BitArray(hash)
		print ("found", i, c.bin[:24]) 
		break

