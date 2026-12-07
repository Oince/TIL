from Crypto.Hash import HMAC

password = input('input password: ')
key = bytes(password, 'ascii')

h=HMAC.new(key) 

with open('1.txt', 'rb') as infile:
	with open('H.txt', 'wb') as outfile:
		chunk = infile.read()
		h.update(chunk)
		outfile.write(chunk)

		mac= h.digest()
		print(f'hmac: {mac}')
			
		outfile.write(mac)	
		

		




