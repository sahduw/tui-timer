#ifndef ARGS_H
#define ARGS_H

typedef enum{
	PARSE_SUCCESS = 0,
	PARSE_ERR_EMPTY,
	PARSE_ERR_RANGE,
	PARSE_ERR_INVAL,
	PARSE_ERR_BOUNDS
} ParseStatus;

ParseStatus parse_input(char *str, long *result);
const char *status_to_string(ParseStatus status);

#endif
