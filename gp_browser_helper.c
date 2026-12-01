/*
 * OpenConnect (SSL + DTLS) VPN client
 *
 * Copyright © 2023 Jan-Michael Brummer <jan-michael.brummer1@volkswagen.de>
 *
 * This program is free software; you can redistribute it and/or
 * modify it under the terms of the GNU Lesser General Public License
 * version 2.1, as published by the Free Software Foundation.
 *
 * This program is distributed in the hope that it will be useful, but
 * WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 * Lesser General Public License for more details.
 */

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/stat.h>
#include <sys/types.h>

#ifndef _WIN32
#include <pwd.h>
#endif

#define DATA_FILE_NAME "globalprotect.dat"

#define CALLBACK_PREFIX "globalprotectcallback:"

/* Must match get_user_cache_dir() in auth-globalprotect.c */
static char *get_user_cache_dir(void)
{
	char *cache_dir;
	int cache_dir_len;
#ifndef _WIN32
	struct passwd *pw = getpwuid(getuid());
	const char *home = pw ? pw->pw_dir : getenv("HOME");
#else
	/* TODO: Add WIN32 implementation */
	const char *home = "";
#endif

	if (!home)
		return NULL;

	cache_dir_len = strlen(home) + strlen("/.cache/openconnect") + 1;
	cache_dir = malloc(cache_dir_len);
	if (!cache_dir)
		return NULL;

	/* Ensure that the openconnect cache dir exists */
#ifndef _WIN32
	snprintf(cache_dir, cache_dir_len, "%s/.cache", home);
	mkdir(cache_dir, 0700);
	snprintf(cache_dir, cache_dir_len, "%s/.cache/openconnect", home);
	mkdir(cache_dir, 0700);
#else
	snprintf(cache_dir, cache_dir_len, "%s/.cache/openconnect", home);
	mkdir(cache_dir);
#endif

	return cache_dir;
}

int main(int argc, char **argv)
{
	FILE *fp;
	char *callback_data;
	char *oc_cache_dir;
	char *data_file;
	int data_file_len;
	int ret = 1;

	/* callback_data format:
	 * globalprotectcallback:DATA
	 *
	 * DATA:
	 * - Using CAS: cas-as=1&un=<USER>&token=<TOKEN>
	 * - Without CAS: <TOKEN>
	 *
	 * As we just want the data, we skip the prefix
	 */
	if (argc < 2 || strncmp(argv[1], CALLBACK_PREFIX, strlen(CALLBACK_PREFIX))) {
		fprintf(stderr, "Usage: %s " CALLBACK_PREFIX "DATA\n", argv[0]);
		return 1;
	}
	callback_data = argv[1] + strlen(CALLBACK_PREFIX);

	oc_cache_dir = get_user_cache_dir();
	if (!oc_cache_dir)
		return 1;

	data_file_len = strlen (oc_cache_dir) + strlen (DATA_FILE_NAME) + 2;
	data_file = malloc (data_file_len);
	if (!data_file)
		return 1;
	snprintf(data_file, data_file_len, "%s/%s", oc_cache_dir, DATA_FILE_NAME);

	/* The data is a login token: keep it private to the user */
	umask(077);
	fp = fopen(data_file, "w");
	if (fp) {
		if (fwrite(callback_data, strlen(callback_data), 1, fp) == 1)
			ret = 0;
		/* openconnect acts when the file is closed after writing */
		if (fclose (fp))
			ret = 1;
	}
	if (ret)
		perror(data_file);

	free(data_file);
	free(oc_cache_dir);

	return ret;
}
