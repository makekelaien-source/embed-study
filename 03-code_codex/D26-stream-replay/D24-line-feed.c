#include "D24-command-stream.h"
#include <stdio.h>
#include <string.h>
/*逐个输入ch，攒到了RUN STOP，就写到OUT*/
enum LineResult line_feed( struct LineParser *parser, char ch, char out[D24_LINE_PAYLOAD_CAPACITY + 1]){
    if (parser->dropping == 1)
    {
        if (ch == '\n')
        {
            parser->length = 0;
            parser->dropping = 0;
            return LINE_REJECTED;
        }
        return LINE_WAIT ;
    }
    parser->text[parser->length] = ch ;
    parser->length ++ ;
    if (parser->length == 5 && parser->text[parser->length-1] != '\n')
    {
        parser->length = 0;
        parser->dropping = 1;
        return LINE_WAIT;
    }else if (ch == '\n')
    {
        parser->text[parser->length-1] = '\0'; 
        parser->length = 0 ;
        if (strncmp (parser->text , "RUN",4) == 0 || strncmp (parser->text , "STOP",5) == 0)
        {
            for (int i = 0; i < D24_LINE_PAYLOAD_CAPACITY+1; i++)
            {
                out[i] = parser->text[i];
                if (parser->text[i] == '\0')
                {
                    break;
                } 
            }
            parser->dropping = 0;
            return LINE_READY;
        }
        else {
            parser->dropping = 0;
            parser->length = 0;
            return LINE_REJECTED;
        }
    }else return LINE_WAIT ;
}