import sys 
n = int(input()) 

ans = 'F'
expected = ''
sys.stdout.write(ans + '\n')

while True:
    expected = sys.stdin.read(1)
    if not expected or n == 1:  
            break

    if(ans == expected):
        if ans == 'F': 
            ans = 'T'
        else: 
            ans = 'F'

    sys.stdout.write(ans + '\n')
    
    n -= 1
