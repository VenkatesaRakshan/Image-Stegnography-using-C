#include <stdio.h>
#include "encode.h"
#include "decode.h"
#include "types.h"
#include<string.h>


OperationType check_operation_type(char *argv[])
{
    if(strcmp(argv[1],"-e")==0)
        return e_encode;
    else if(strcmp(argv[1],"-d")==0)
        return e_decode;
    else
        return e_unsupported;

}

int main(int argc , char *argv[])
{
   OperationType res = check_operation_type(argv);

   if(argc<1){
    printf("Insufficient arguments");
   }

   if(res == e_encode)
   {
        EncodeInfo encinfo;
        if(read_and_validate_encode_args(argv, &encinfo) == e_success)
        {
            do_encoding(&encinfo);
        }
        else
        {
            printf("A Error"); 
        }
   }
   else if(res == e_decode)
   {    
        DecodeInfo decinfo;
        if(read_and_validate_decode_args(argv,&decinfo)==e_success){
            do_decoding(&decinfo);
        }
        else{
            printf("A Error:argument not found\n");
        }
   }
   else
   {
        printf("Invalid arguments passed\n");
        exit();
    
   }
}
