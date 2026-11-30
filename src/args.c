#include "args.h"
#include <stdlib.h>
#include <errno.h>

ParseStatus parse_input(char *str, long *result){
	errno = 0;
	char *endptr;

	if(str == NULL || *str == '\0'){
		return PARSE_ERR_EMPTY;
	}

	*result = strtol(str, &endptr, 10);

	if(errno == ERANGE){
		return PARSE_ERR_RANGE;
	}
	if(*endptr != '\0'){
		return PARSE_ERR_INVAL;
	}

	if(*result <= 0 || *result >= 100000){
		return PARSE_ERR_BOUNDS;
	}

	return PARSE_SUCCESS;
}

const char *status_to_string(ParseStatus status){
	switch(status){
		case PARSE_ERR_EMPTY:
			return "Input can't be NULL or empty.";
		case PARSE_ERR_RANGE:
			return "Input exceeds long data type limits.";
		case PARSE_ERR_INVAL:
			return "Input contains non-numeric characters.";
		case PARSE_ERR_BOUNDS:
			return "Timer duration must be between 1 until 99999.";
		default:
			return "Parse success.";
	}
}
