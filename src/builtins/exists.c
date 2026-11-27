#include <stdbool.h>

#include "../arraylist.h"
#include "../log.h"
#include "../builtin.h"

int builtin_exists(arraylist* args, int count, arraylist* out) {
	if (count != 1) {
		log_error("@exists(): Expects one arguments");
		return BUILTIN_ERROR;
	}

	char* ret = "true";

	foreach (char*, path, args[0]) {
		if (file_exists(*path))
			continue;
		
		ret = "false";
	}

	arraylist_append(out, &ret);
	return BUILTIN_OK;
}
