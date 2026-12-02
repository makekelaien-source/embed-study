#include "D24-command-stream.h"
#include <stdio.h>

enum LineResult line_feed( struct LineParser *parser, char ch, char out[D24_LINE_PAYLOAD_CAPACITY + 1]){
    parser->text[parser->length] = ch ;
    parser->length ++ ;
    if (parser->length == 5 && parser->text[parser->length] != '\n')
    {
        parser->length = 0;
        return LINE_REJECTED;
    }else if (ch == '\n')
    {
        if (parser->text == "RUN\n" || "STOP\n")
        {
            out = parser->text;
            return LINE_READY;
        }
        else {
            parser->length = 0;
            return LINE_REJECTED;
        }
    }else return LINE_WAIT ;
}