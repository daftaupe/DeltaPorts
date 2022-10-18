--- libraries/Cabal/Cabal/src/Distribution/Simple/GHC.hs.orig	2022-10-16 22:16:26.014050000 +0200
+++ libraries/Cabal/Cabal/src/Distribution/Simple/GHC.hs	2022-10-16 22:16:48.913534000 +0200
@@ -1737,7 +1737,7 @@
         _                                              -> False
     supportRPaths OpenBSD     = False
     supportRPaths NetBSD      = False
-    supportRPaths DragonFly   = False
+    supportRPaths DragonFly   = True
     supportRPaths Solaris     = False
     supportRPaths AIX         = False
     supportRPaths HPUX        = False
