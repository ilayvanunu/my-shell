#ifndef PATH_H
#define PATH_H

// Returns a newly allocated string, or NULL. The caller must free it !
char *find_in_path(const char *name);

#endif