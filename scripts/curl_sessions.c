#include <pthread.h>
#include <stdio.h>
#include <time.h>
#include <string.h>
#include <unistd.h>

// ios_system can turn abort() into a thread exit. Check each worker result.
#define CHECK(expr)                                                            \
  do {                                                                         \
    if (!(expr)) {                                                             \
      dprintf(1, "Failed: %s\n", #expr);                                       \
      return NULL;                                                             \
    }                                                                          \
  } while (0)

extern int curl_main(int, char **);
extern char *curl_getenv(const char *);
extern void curl_free(void *);
extern int ios_setenv(const char *, const char *, int);
extern void ios_switchSession(const void *);
extern void ios_setStreams(FILE *, FILE *, FILE *);
extern void *ios_session_get(const void *);
extern void *ios_session_get_params(void *);
extern int ios_session_request_cancel(void *);
extern void ios_session_release(void *);
extern void ios_sessionClearCancel(void);
extern int ios_sessionCancelFD(void);
extern void ios_releaseCurrentSession(void);

static int ids[6];
static char *base;

static void *cancel(void *key) {
  usleep(200000);
  void *r = ios_session_get(key);
  CHECK(r && ios_session_request_cancel(ios_session_get_params(r)) == 0);
  ios_session_release(r);
  return key;
}

static void *run(void *key) {
  ios_switchSession(key);
  CHECK(ios_sessionCancelFD() >= 0);
  char url[200], want[64], buf[4096], diag[4096];
  int id = *(int *)key;
  for (int i = 0; i < 12; i++) {
    FILE *out = tmpfile(), *err = tmpfile();
    CHECK(out && err);
    ios_setStreams(stdin, out, err);
    int stop = id == 0 && i == 1;
    snprintf(want, sizeof want, "worker%d-%d", id, i);
    CHECK(ios_setenv("SSL_CERT_FILE", want, 1) == 0);
    char *ca = curl_getenv("SSL_CERT_FILE");
    CHECK(ca && !strcmp(ca, want));
    curl_free(ca);
    snprintf(url, sizeof url, "%s/%s", base, stop ? "slow" : want);
    char *ver[] = {"curl", "-q", "--version", NULL};
    char *args[] = {"curl",       "-q",         "--noproxy", "*",
                    "--parallel", "--max-time", "5",         "--retry",
                    "1",          url,          NULL};
    pthread_t c;
    if (stop)
      CHECK(!pthread_create(&c, NULL, cancel, key));
    double start = clock_gettime_nsec_np(CLOCK_MONOTONIC) / 1e9;
    int rc = i ? curl_main(10, args) : curl_main(3, ver);
    double elapsed = clock_gettime_nsec_np(CLOCK_MONOTONIC) / 1e9 - start;
    rewind(out);
    rewind(err);
    buf[fread(buf, 1, sizeof(buf) - 1, out)] = 0;
    diag[fread(diag, 1, sizeof(diag) - 1, err)] = 0;
    if (stop) {
      void *result = NULL;
      CHECK(!pthread_join(c, &result) && result == key);
      dprintf(1, "cancel rc=%d time=%.3f\n", rc, elapsed);
      CHECK(rc == 42 && elapsed > 0.15 && elapsed < 1.5);
      ios_sessionClearCancel();
    } else if (!i) {
      if (!id)
        dprintf(1, "%s", buf);
      CHECK(!rc && strstr(buf, "libcurl/") && strstr(buf, "OpenSSL/") &&
            strstr(buf, "\nProtocols:") && strstr(buf, "\nFeatures:") &&
            buf[strlen(buf) - 1] == '\n');
    } else if (rc || strcmp(want, buf) || !strstr(diag, "DL% UL%")) {
      dprintf(1, "expected=%s rc=%d out=%s err=%s\n", want, rc, buf, diag);
      return NULL;
    }
    ios_setStreams(stdin, stdout, stderr);
    fclose(out);
    fclose(err);
  }
  ios_releaseCurrentSession();
  return key;
}

int main(int argc, char **argv) {
  if (argc != 2)
    return 1;
  base = argv[1];
  pthread_t threads[6];
  for (int i = 0; i < 6; i++) {
    ids[i] = i;
    if (pthread_create(threads + i, NULL, run, ids + i))
      return 1;
  }
  for (int i = 0; i < 6; i++) {
    void *r = NULL;
    pthread_join(threads[i], &r);
    if (r != ids + i)
      return 2;
  }
  puts("72 invocations passed");
}
