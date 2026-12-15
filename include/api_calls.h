#ifndef API_CALLS_H
#define API_CALLS_H
char* fetch_token(void);
size_t write_callback(char *ptr, size_t size, size_t nmemb, void *userdata);
int api_request(FILE *fptr, char *link);
int call_reviews(void);
int call_lessons(void);
int call_subjects(FILE *jptr, FILE *sptr);
#endif
