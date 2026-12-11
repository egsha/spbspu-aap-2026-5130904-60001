#ifndef STRING_OPS_HPP
#define STRING_OPS_HPP

namespace sharov {
  int spcRmv(const char *src, char *dst, int dst_capacity);
  int decRmv(const char *src, char *dst, int dst_capacity);
  int latRmv(const char *src, char *dst, int dst_capacity);
  int cmnSym(const char *src, char *dst, int dst_capacity);
  int uncSym(const char *src, char *dst, int dst_capacity);
  int repSym(const char *src, char *dst, int dst_capacity);
  int difLat(const char *src, char *dst, int dst_capacity);
  int hasRep(const char *src, char *dst, int dst_capacity);
  int seqSym(const char *src, char *dst, int dst_capacity);
  int rplSym(const char *src, char *dst, int dst_capacity);
  int uppLow(const char *src, char *dst, int dst_capacity);
  int uniTwo(const char *src, char *dst, int dst_capacity);
  int hasSam(const char *src, char *dst, int dst_capacity);
  int shrSym(const char *src, char *dst, int dst_capacity);
  int excSnd(const char *src, char *dst, int dst_capacity);
  int dgtSnd(const char *src, char *dst, int dst_capacity);
  int repDgt(const char *src, char *dst, int dst_capacity);
  int rmvVow(const char *src, char *dst, int dst_capacity);
  int frqTop(const char *src, char *dst, int dst_capacity);
  int latTwo(const char *src, char *dst, int dst_capacity);
}

#endif
