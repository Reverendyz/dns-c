dns: remove
	cc -Wall -Wextra -o dns dns.c && echo "Built ./dns with no errors"

remove:
	rm dns