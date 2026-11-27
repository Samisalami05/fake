#include "../arraylist.h"
#include "../log.h"

#include <stdbool.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "../file.h"


#ifndef _WIN32
#include <sys/stat.h>
#include <fnmatch.h>
#endif

// TODO: Add [A-Z_0-9] matching
static bool match(const char* str, const char* pattern) {
	int str_pos = 0;
	int pos = 0;
	
	while (pattern[pos] && str[str_pos] && pattern[pos] != '*') {
		if (str[str_pos] != pattern[pos]) return false;
		str_pos++;
		pos++;
	}

	// TODO: This is probably incorrect
	if ((!str[str_pos] && !pattern[pos]) || !pattern[pos]) return true;

	pos++; // Skip the '*'

	char expected = pattern[pos];
	while (str[str_pos]) {
		if (str[str_pos] == expected) {
			if (!match(str + str_pos, pattern + pos)) return false;
		}
		str_pos++;
	}

	return true;
}

static bool matchn(char* str, arraylist patterns) {
	if (patterns.count == 0) return true;
	foreach (char*, pattern, patterns) {
		if (match(str, *pattern)) {
			return true;
		}
	}
	return false;
}

static bool read_dir_match(char* path, arraylist patterns, arraylist* out) {
	Dir dir;
	if (!open_dir(path, &dir))
		return false;

	DirEntry entry;
	while (read_dir(&dir, &entry)) {
		char* name = entry_name(&entry);
		if (strcmp(name, ".") == 0 || strcmp(name, "..") == 0)
			continue;

		int len = strlen(name);
		int path_len = strlen(path);

		char* cstr = malloc(path_len + 1 + len + 1);
		memcpy(cstr, path, path_len);

		cstr[path_len] = '/';

		memcpy(cstr + path_len + 1, name, len);
		cstr[path_len + 1 + len] = '\0';

		if (matchn(cstr, patterns)) {
			arraylist_append(out, &cstr);
		}
	}

	close_dir(&dir);
	return true;
}

bool builtin_readdir(arraylist* args, int count, arraylist* out) {
	if (count == 0 || count > 2) {
		log_error("@readdir(): Expected one or two arguments, got %d", count);
		return false;
	}

	arraylist dirs = args[0];
	arraylist patterns = count == 2 ? args[1] : (arraylist){0};

	foreach (char*, dir_name, dirs) {
		if (!read_dir_match(*dir_name, patterns, out))
			log_error("@readdir(): Failed to open dir '%s'", *dir_name);
	}

	return true;
}
