#include <string.h>
#include <stdlib.h>
#include <stdio.h>

// Extracts the substring from codepoint index start (inclusive) to end (exclusive)
void utf8_substring(const char str[], int start, int end) {
    //Implement utf8_substring in the body of this function!
    	int byte_index =0;
	int codepoint =0;
	int start_byte =-1; 
	int end_byte =-1; 

	while (str[byte_index] != '\0'){
		if (codepoint == start){
			start_byte = byte_index;	
		}
		
		const unsigned char c = str[byte_index];
		int char_len = 1; 

		if ((c & 0b10000000) ==0b00000000){
			char_len = 1;
		}else if ((c  & 0b11100000) == 0b11000000){
			char_len = 2;
		} else if ((c & 0b11110000) == 0b11100000){
			char_len =  3;
		} else if ((c & 0b11111000) == 0b11110000){
			char_len = 4;
		}

		byte_index += char_len; 
		codepoint ++; 

		if (codepoint == end){
			end_byte = byte_index; 
			break;
		}
	}
	if (end_byte ==-1){
		end_byte = byte_index;
	}

	if (start_byte == -1){
		printf("\n");
		return;
	}

	for (int i = start_byte; i < end_byte && str[i] != '\0'; i++){
		printf("%c", str[i]);
	}
	printf("\n");
}

int main(int argc, char** argv) {
        char buffer[1024];
        int start, end;

        while (fgets(buffer, sizeof(buffer), stdin)) {
                // Remove newline
                size_t len = strlen(buffer);
                if (len > 0 && buffer[len-1] == '\n') buffer[len-1] = '\0';

                // Parse end from end
                char* endptr = strrchr(buffer, ' ');
                if (!endptr) continue;
                end = atoi(endptr + 1);
                *endptr = '\0';

                // Parse start
                char* startptr = strrchr(buffer, ' ');
                if (!startptr) continue;
                start = atoi(startptr + 1);
                *startptr = '\0';

                // buffer now holds the string
                utf8_substring(buffer, start, end);
        }
}
