from Crypto.Hash import HMAC

password = input('input password: ')
key = bytes(password, 'ascii')

h=HMAC.new(key) 

with open('H.txt', 'rb') as infile:
	chunk = infile.read()
	content = chunk[:-16]
	mac1 = chunk[-16:]

	print(f'origin hmac: {mac1}')

	h.update(content)
	mac2 = h.digest()
	print(f'computed hmac: {mac2}')

	if mac1 == mac2:
		print('OK')
	else:
		print('NOK')
		
			
		

		




