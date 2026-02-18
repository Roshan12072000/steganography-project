#include <stdio.h>
#include<string.h>
#include "encode.h"
#include "decode.h"
#include "types.h"

int main(int argc, char *argv[])
{
     EncodeInfo encInfo;
     DecodeInfo decInfo;
     // check the operation type
     // call the check argument type
     if(argc == 1){
          printf("./a.out: Encoding: ./a.out -e <.bmp file> <.txt file> [output file]\n");
          printf("./a.out: Decoding: ./a.out -d <.bmp file> [output file]\n");
          return 0;
     }
     if(argc == 2){
          if(!strcmp(argv[1], "-e")){
          printf("./a.out: Encoding: ./a.out -e <.bmp file> <.txt file> [output file]\n");
          return 0;
          }
          if(!strcmp(argv[1], "-d")){
         printf("./a.out: Decoding: ./a.out -d <.bmp file> [output file]\n");
          return 0;
          }
     }
     
     int sts = check_operation_type(argv);
     if (sts == 0)
     {
           read_and_validate_encode_args(argc, argv, &encInfo);
          if (argc >= 4 && argc <= 5)
          {
               // start the encoding
               do_encoding(&encInfo);
          }
          else
          {
               printf("Insufficient argument\n");
          }
     }
     else if (sts == 1)
     {
          read_and_validate_decode_args(argc, argv, &decInfo);
          if (argc >= 3 && argc <= 4)
          {
               do_decoding(&decInfo);
          }
          else
               printf("Invalid number of arguments\n");
     }
     else
     {
          printf("%d", sts);
     }
     return 0;
}
