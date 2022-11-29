--- dragonflybsd/Platform.c.orig	2022-11-29 15:04:07.229269000 +0100
+++ dragonflybsd/Platform.c	2022-11-29 15:25:39.553506000 +0100
@@ -127,17 +127,22 @@
 }
 
 int Platform_getUptime() {
-   struct timeval bootTime, currTime;
+   struct timespec bootTimeTs, currTimeTs;
+   struct timeval bootTimeTv, currTimeTv;
    int mib[2] = { CTL_KERN, KERN_BOOTTIME };
-   size_t size = sizeof(bootTime);
+   size_t size = sizeof(bootTimeTs);
 
-   int err = sysctl(mib, 2, &bootTime, &size, NULL, 0);
+   int err = sysctl(mib, 2, &bootTimeTs, &size, NULL, 0);
    if (err) {
       return -1;
    }
-   gettimeofday(&currTime, NULL);
 
-   return (int) difftime(currTime.tv_sec, bootTime.tv_sec);
+   TIMESPEC_TO_TIMEVAL(&currTimeTv, &currTimeTs);
+   gettimeofday(&currTimeTv, NULL);
+
+   TIMESPEC_TO_TIMEVAL(&bootTimeTv, &bootTimeTs);
+
+   return (int) difftime(currTimeTv.tv_sec, bootTimeTv.tv_sec);
 }
 
 void Platform_getLoadAverage(double* one, double* five, double* fifteen) {
@@ -222,10 +227,26 @@
    this->values[1] = NAN;
 }
 
+extern char **DragonFlyBSDGet_env(pid_t pid);
+
 char* Platform_getProcessEnv(pid_t pid) {
-   // TODO
-   (void)pid;  // prevent unused warning
-   return NULL;
+   char *env = NULL, **fenv = NULL, *ptr = NULL;
+   size_t size = 0;
+
+   fenv = DragonFlyBSDGet_env(pid);
+
+   if (fenv) {
+      ptr = fenv[0];
+      while (ptr && *ptr) {
+         size += strlen(ptr) + 1;
+         ptr += strlen(ptr) + 1;
+      }
+      env = xMalloc(size+2);
+      memcpy(env, fenv[0], size);
+      env[size] = 0;
+      env[size+1] = 0;
+   }
+   return env;
 }
 
 char* Platform_getInodeFilename(pid_t pid, ino_t inode) {
