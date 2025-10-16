#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netdb.h>
#include <err.h>
#include <string.h>
#include <arpa/inet.h>

int main(int argc, char *argv[])
{
  if (argc != 2)
  {
    printf("Argument not set!\n");
    exit(-1);
  }

  char *node = argv[1];

  printf("Searching node %s\n", node);

  struct addrinfo hints, *res, *res0;
  memset(&hints, 0, sizeof(hints));
  hints.ai_family = AF_UNSPEC;
  hints.ai_socktype = 0;
  hints.ai_protocol = 0;
  
  int result = getaddrinfo(node, "http", &hints, &res0);
  if (result)
  {
    errx(1, "%s", gai_strerror(result));
  }

  for (res = res0; res != NULL; res = res->ai_next)
  {
    printf("AI_FAMILY = %s\n", res->ai_family == AF_INET ? "IPv4" : "IPv6");
    
    char ipstr[INET6_ADDRSTRLEN];
    if (res->ai_family == AF_INET6) 
    {
      struct sockaddr_in6* sin = (struct sockaddr_in6*) res->ai_addr;
      inet_ntop(AF_INET6, &sin->sin6_addr, ipstr, sizeof(ipstr));
      printf("IPv6 Address: %s\n", ipstr);
    } else 
    {
      struct sockaddr_in* sin = (struct sockaddr_in*) res->ai_addr;
      inet_ntop(AF_INET, &sin->sin_addr, ipstr, sizeof(ipstr));
      printf("IPv4 Address: %s\n", ipstr);
    }
    printf("addrlen: %d\n", res->ai_addrlen);
    printf("flags: %d\n", res->ai_flags);
    printf("socket type: %d\n", res->ai_socktype);
  }
  freeaddrinfo(res0);
  return 0;
}