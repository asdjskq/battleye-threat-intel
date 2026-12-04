// Hex-Rays 9.5 Decompilation of BEDaisy_x64.sys (top 15 .text functions)

// === sub_14000ACED @ 0x14000aced (size=0x1412) ===
void __fastcall sub_14000ACED(int a1, int a2, int a3, int a4)
{
  sub_1400186B5(a1, a2, a3, a4);
  __asm { jmp     rsi }
}


// === sub_14000C0FF @ 0x14000c0ff (size=0x1323) ===
void __fastcall sub_14000C0FF()
{
  __m128i v0; // xmm6
  __m128i v1; // xmm7
  unsigned int v3; // edi
  __m128i v4; // xmm6
  unsigned __int64 v5; // rcx
  unsigned __int64 v6; // rdi
  __m128 v7; // xmm6
  unsigned __int64 v8; // rcx
  __m128i v9; // xmm7
  __m128 v10; // xmm6
  __int64 v11; // rcx
  __int64 v12; // rbp
  __int64 v13; // rdi
  __m128i v14; // xmm6
  unsigned __int64 v15; // xmm7_8

  __asm { smsw    rcx }
  v3 = _mm_movemask_ps((__m128)_mm_sub_epi32(_mm_add_epi64(_mm_srli_si128(v0, 32), v1), v1));
  v4 = (__m128i)((_RCX >> 31) | (v3 - (_RCX >> 31)));
  v5 = (_RCX >> 31) | (v3 - (_RCX >> 31));
  v6 = 24;
  if ( __SETP__(24, 0) )
    v6 = v5;
  v7 = (__m128)_mm_sub_epi16(v4, v4);
  v8 = (v6 >> 63) | (unsigned int)_mm_movemask_ps(v7);
  v9 = _mm_xor_si128(_mm_shufflehi_epi16((__m128i)v7, 16), (__m128i)v7);
  v10 = (__m128)_mm_unpacklo_epi8((__m128i)v7, v9);
  v11 = -(__int64)v8;
  v12 = ((unsigned int)_mm_movemask_epi8(_mm_and_si128(v9, _mm_srli_epi16((__m128i)v10, 0x10u)))
       ^ 0x14000C94DLL)
      & ((unsigned int)_mm_movemask_ps(v10) - v11 - 1);
  v13 = v12 | (unsigned int)_mm_movemask_pd((__m128d)(unsigned __int64)v12);
  if ( v13 < 0 )
    v13 = v12;
  v14 = (__m128i)(v11
                & _mm_andnot_si128(
                    _mm_slli_epi64((__m128i)(unsigned __int64)v12, 0x40u),
                    (__m128i)((unsigned __int64)&loc_140018FC0 - 51970)).m128i_u64[0]);
  v15 = _mm_max_epu8(_mm_shufflehi_epi16(v14, 122), v14).m128i_u64[0];
  __asm { jmp     rcx }
}


// === sub_14001B714 @ 0x14001b714 (size=0xa2e) ===
__int64 __fastcall sub_14001B714(_QWORD *a1, _QWORD *a2, _QWORD *a3, __int64 a4, __int64 a5)
{
  __int64 result; // rax
  unsigned int v10; // ebx
  __int64 v11; // rcx
  __int64 v12; // rdx
  __int64 v13; // [rsp+30h] [rbp-30h] BYREF
  __int64 v14; // [rsp+38h] [rbp-28h] BYREF
  __int64 v15; // [rsp+40h] [rbp-20h] BYREF
  __int64 v16; // [rsp+48h] [rbp-18h] BYREF
  __int64 v17; // [rsp+50h] [rbp-10h] BYREF

  result = sub_14001A094(&v13, &v15, &v14, &v16, &v17, 0);
  if ( (_DWORD)result == 0 )
  {
    v10 = qword_14002C628(a4, a2[1], v13);
    if ( v10 == 0 )
    {
      if ( (unsigned int)((__int64 (__fastcall *)(_QWORD, _QWORD))qword_14002C5C8)(*a1, *a2) == 0
        && a2[2] != 0
        && (unsigned int)((__int64 (__fastcall *)(_QWORD))qword_14002C5C8)(a1[2]) == 0
        && ((unsigned int)((__int64 (__fastcall *)(_QWORD, _QWORD))qword_14002C5C8)(a1[1], a2[1]) == 0
         || (unsigned int)((__int64 (__fastcall *)(_QWORD, __int64))qword_14002C5C8)(a1[1], v13) == 0) )
      {
        sub_14001A050(v13, v15, v14, v16, v17, 0);
        return sub_14001B058(a1, a3, a4, a5);
      }
      v10 = ((__int64 (__fastcall *)(_QWORD, __int64))qword_14002C5A0)(*a1, v14);
      if ( v10 == 0 )
      {
        v10 = ((__int64 (__fastcall *)(_QWORD, __int64))qword_14002C5A0)(a1[1], v16);
        if ( v10 == 0 )
        {
          v10 = ((__int64 (__fastcall *)(_QWORD, __int64))qword_14002C5A0)(a1[2], v17);
          if ( v10 == 0 )
          {
            v11 = a2[2];
            if ( v11 == 0 )
              goto LABEL_21;
            v10 = ((__int64 (__fastcall *)(__int64, __int64))qword_14002C648)(v11, v13);
            if ( v10 == 0 )
            {
              v10 = ((__int64 (__fastcall *)(__int64, __int64, __int64))qword_14002C6A0)(v13, a4, a5);
              if ( v10 == 0 )
              {
                v10 = qword_14002C638(v13, v14, v14);
                if ( v10 == 0 )
                {
                  v10 = ((__int64 (__fastcall *)(__int64, __int64, __int64))qword_14002C6A0)(v14, a4, a5);
                  if ( v10 == 0 )
                  {
                    v10 = qword_14002C638(a2[2], v13, v13);
                    if ( v10 == 0 )
                    {
                      v10 = ((__int64 (__fastcall *)(__int64, __int64, __int64))qword_14002C6A0)(v13, a4, a5);
                      if ( v10 == 0 )
                      {
                        v10 = qword_14002C638(v13, v16, v16);
                        if ( v10 == 0 )
                        {
                          v10 = ((__int64 (__fastcall *)(__int64, __int64, __int64))qword_14002C6A0)(v16, a4, a5);
                          if ( v10 == 0 )
                          {
LABEL_21:
                            v10 = ((__int64 (__fastcall *)(__int64, __int64))qword_14002C648)(v17, v13);
                            if ( v10 == 0 )
                            {
                              v10 = ((__int64 (__fastcall *)(__int64, __int64, __int64))qword_14002C6A0)(v13, a4, a5);
                              if ( v10 == 0 )
                              {
                                v10 = qword_14002C638(*a2, v13, v15);
                                if ( v10 == 0 )
                                {
                                  v10 = ((__int64 (__fastcall *)(__int64, __int64, __int64))qword_14002C6A0)(
                                          v15,
                                          a4,
                                          a5);
                                  if ( v10 == 0 )
                                  {
                                    v10 = qword_14002C638(v17, v13, v13);
                                    if ( v10 == 0 )
                                    {
                                      v10 = ((__int64 (__fastcall *)(__int64, __int64, __int64))qword_14002C6A0)(
                                              v13,
                                              a4,
                                              a5);
                                      if ( v10 == 0 )
                                      {
                                        v10 = qword_14002C638(a2[1], v13, v13);
                                        if ( v10 == 0 )
                                        {
                                          v10 = ((__int64 (__fastcall *)(__int64, __int64, __int64))qword_14002C6A0)(
                                                  v13,
                                                  a4,
                                                  a5);
                                          if ( v10 == 0 )
                                          {
                                            v10 = qword_14002C628(v16, v13, v16);
                                            if ( v10 == 0
                                              && ((unsigned int)((__int64 (__fastcall *)(__int64, _QWORD))qword_14002C5D0)(
                                                                  v16,
                                                                  0) != -1
                                               || (v10 = ((__int64 (__fastcall *)(__int64, __int64, __int64))qword_14002C618)(
                                                           v16,
                                                           a4,
                                                           v16)) == 0) )
                                            {
                                              v10 = ((__int64 (__fastcall *)(__int64, __int64, __int64))qword_14002C618)(
                                                      v13,
                                                      v13,
                                                      v13);
                                              if ( v10 == 0
                                                && ((unsigned int)((__int64 (__fastcall *)(__int64, __int64))qword_14002C5C8)(
                                                                    v13,
                                                                    a4) == -1
                                                 || (v10 = qword_14002C628(v13, a4, v13)) == 0) )
                                              {
                                                v10 = ((__int64 (__fastcall *)(__int64, __int64, __int64))qword_14002C618)(
                                                        v13,
                                                        v16,
                                                        v13);
                                                if ( v10 == 0
                                                  && ((unsigned int)((__int64 (__fastcall *)(__int64, __int64))qword_14002C5C8)(
                                                                      v13,
                                                                      a4) == -1
                                                   || (v10 = qword_14002C628(v13, a4, v13)) == 0) )
                                                {
                                                  v10 = qword_14002C628(v14, v15, v14);
                                                  if ( v10 == 0
                                                    && ((unsigned int)((__int64 (__fastcall *)(__int64, _QWORD))qword_14002C5D0)(
                                                                        v14,
                                                                        0) != -1
                                                     || (v10 = ((__int64 (__fastcall *)(__int64, __int64, __int64))qword_14002C618)(
                                                                 v14,
                                                                 a4,
                                                                 v14)) == 0) )
                                                  {
                                                    v10 = ((__int64 (__fastcall *)(__int64, __int64, __int64))qword_14002C618)(
                                                            v15,
                                                            v15,
                                                            v15);
                                                    if ( v10 == 0
                                                      && ((unsigned int)((__int64 (__fastcall *)(__int64, __int64))qword_14002C5C8)(
                                                                          v15,
                                                                          a4) == -1
                                                       || (v10 = qword_14002C628(v15, a4, v15)) == 0) )
                                                    {
                                                      v10 = ((__int64 (__fastcall *)(__int64, __int64, __int64))qword_14002C618)(
                                                              v15,
                                                              v14,
                                                              v15);
                                                      if ( v10 == 0
                                                        && ((unsigned int)((__int64 (__fastcall *)(__int64, __int64))qword_14002C5C8)(
                                                                            v15,
                                                                            a4) == -1
                                                         || (v10 = qword_14002C628(v15, a4, v15)) == 0) )
                                                      {
                                                        v12 = a2[2];
                                                        if ( v12 == 0
                                                          || (v10 = qword_14002C638(v17, v12, v17)) == 0
                                                          && (v10 = ((__int64 (__fastcall *)(__int64, __int64, __int64))qword_14002C6A0)(
                                                                      v17,
                                                                      a4,
                                                                      a5)) == 0 )
                                                        {
                                                          v10 = qword_14002C638(v17, v14, v17);
                                                          if ( v10 == 0 )
                                                          {
                                                            v10 = ((__int64 (__fastcall *)(__int64, __int64, __int64))qword_14002C6A0)(
                                                                    v17,
                                                                    a4,
                                                                    a5);
                                                            if ( v10 == 0 )
                                                            {
                                                              v10 = qword_14002C638(v13, v14, v13);
                                                              if ( v10 == 0 )
                                                              {
                                                                v10 = ((__int64 (__fastcall *)(__int64, __int64, __int64))qword_14002C6A0)(
                                                                        v13,
                                                                        a4,
                                                                        a5);
                                                                if ( v10 == 0 )
                                                                {
                                                                  v10 = ((__int64 (__fastcall *)(__int64, __int64))qword_14002C648)(
                                                                          v14,
                                                                          v14);
                                                                  if ( v10 == 0 )
                                                                  {
                                                                    v10 = ((__int64 (__fastcall *)(__int64, __int64, __int64))qword_14002C6A0)(
                                                                            v14,
                                                                            a4,
                                                                            a5);
                                                                    if ( v10 == 0 )
                                                                    {
                                                                      v10 = qword_14002C638(v15, v14, v15);
                                                                      if ( v10 == 0 )
                                                                      {
                                                                        v10 = ((__int64 (__fastcall *)(__int64, __int64, __int64))qword_14002C6A0)(
                                                                                v15,
                                                                                a4,
                                                                                a5);
                                                                        if ( v10 == 0 )
                                                                        {
                                                                          v10 = qword_14002C638(v13, v14, v13);
                                                                          if ( v10 == 0 )
                                                                          {
                                                                            v10 = ((__int64 (__fastcall *)(__int64, __int64, __int64))qword_14002C6A0)(
                                                                                    v13,
                                                                                    a4,
                                                                                    a5);
                                                                            if ( v10 == 0 )
                                                                            {
                                                                              v10 = ((__int64 (__fastcall *)(__int64, __int64))qword_14002C648)(
                                                                                      v16,
                                                                                      v14);
                                                                              if ( v10 == 0 )
                                                                              {
                                                                                v10 = ((__int64 (__fastcall *)(__int64, __int64, __int64))qword_14002C6A0)(
                                                                                        v14,
                                                                                        a4,
                                                                                        a5);
                                                                                if ( v10 == 0 )
                                                                                {
                                                                                  v10 = qword_14002C628(v14, v15, v14);
                                                                                  if ( v10 == 0
                                                                                    && ((unsigned int)((__int64 (__fastcall *)(__int64, _QWORD))qword_14002C5D0)(v14, 0) != -1
                                                                                     || (v10 = ((__int64 (__fastcall *)(__int64, __int64, __int64))qword_14002C618)(
                                                                                                 v14,
                                                                                                 a4,
                                                                                                 v14)) == 0) )
                                                                                  {
                                                                                    v10 = qword_14002C628(v15, v14, v15);
                                                                                    if ( v10 == 0
                                                                                      && ((unsigned int)((__int64 (__fastcall *)(__int64, _QWORD))qword_14002C5D0)(v15, 0) != -1
                                                                                       || (v10 = ((__int64 (__fastcall *)(__int64, __int64, __int64))qword_14002C618)(
                                                                                                   v15,
                                                                                                   a4,
                                                                                                   v15)) == 0) )
                                                                                    {
                                                                                      v10 = qword_14002C628(
                                                                                              v15,
                                                                                              v14,
                                                                                              v15);
                                                                                      if ( v10 == 0
                                                                                        && ((unsigned int)((__int64 (__fastcall *)(__int64, _QWORD))qword_14002C5D0)(v15, 0) != -1
                                                                                         || (v10 = ((__int64 (__fastcall *)(__int64, __int64, __int64))qword_14002C618)(
                                                                                                     v15,
                                                                                                     a4,
                                                                                                     v15)) == 0) )
                                                                                      {
                                                                                        v10 = qword_14002C638(
                                                                                                v15,
                                                                                                v16,
                                                                                                v15);
                                                                                        if ( v10 == 0 )
                                                                                        {
                                                                                          v10 = ((__int64 (__fastcall *)(__int64, __int64, __int64))qword_14002C6A0)(
                                                                                                  v15,
                                                                                                  a4,
                                                                                                  a5);
                                                                                          if ( v10 == 0 )
                                                                                          {
                                                                                            v10 = qword_14002C628(
                                                                                                    v15,
                                                                                                    v13,
                                                                                                    v16);
                                                                                            if ( v10 == 0
                                                                                              && ((unsigned int)((__int64 (__fastcall *)(__int64, _QWORD))qword_14002C5D0)(v16, 0) != -1
                                                                                               || (v10 = ((__int64 (__fastcall *)(__int64, __int64, __int64))qword_14002C618)(v16, a4, v16)) == 0)
                                                                                              && ((int)((__int64 (__fastcall *)(__int64))qword_14002C5C0)(v16) <= 0
                                                                                               || (((__int64 (__fastcall *)(__int64, _QWORD))qword_14002C5B8)(
                                                                                                     v16,
                                                                                                     0)
                                                                                                 & 1) == 0
                                                                                               || (v10 = ((__int64 (__fastcall *)(__int64, __int64, __int64))qword_14002C618)(v16, a4, v16)) == 0) )
                                                                                            {
                                                                                              v10 = ((__int64 (__fastcall *)(__int64, __int64))qword_14002C658)(v16, v16);
                                                                                              if ( v10 == 0 )
                                                                                              {
                                                                                                v10 = ((__int64 (__fastcall *)(__int64, _QWORD))qword_14002C5A0)(v14, *a3);
                                                                                                if ( v10 == 0 )
                                                                                                {
                                                                                                  v10 = ((__int64 (__fastcall *)(__int64, _QWORD))qword_14002C5A0)(v16, a3[1]);
                                                                                                  if ( v10 == 0 )
                                                                                                    v10 = ((__int64 (__fastcall *)(__int64, _QWORD))qword_14002C5A0)(v17, a3[2]);
                                                                                                }
                                                                                              }
                                                                                            }
                                                                                          }
                                                                                        }
                                                                                      }
                                                                                    }
                                                                                  }
                                                                                }
                                                                              }
                                                                            }
                                                                          }
                                                                        }
                                                                      }
                                                                    }
                                                                  }
                                                                }
                                                              }
                                                            }
                                                          }
                                                        }
                                                      }
                                                    }
                                                  }
                                                }
                                              }
                                            }
                                          }
                                        }
                                      }
                                    }
                                  }
                                }
                              }
                            }
                          }
                        }
                      }
                    }
                  }
                }
              }
            }
          }
        }
      }
    }
    sub_14001A050(v13, v15, v14, v16, v17, 0);
    return v10;
  }
  return result;
}


// === sub_140007903 @ 0x140007903 (size=0x940) ===
// local variable allocation has failed, the output may be wrong!
void __fastcall sub_140007903(
        __int64 a1,
        __int64 a2,
        __int64 a3,
        double a4,
        int a5,
        int a6,
        int a7,
        int a8,
        int a9,
        int a10,
        int a11)
{
  __m128i v11; // xmm1
  __int64 v12; // rcx
  unsigned __int64 v13; // rdx
  __m128d v15; // xmm1
  __m128i v16; // xmm2
  __m128i v17; // xmm1
  unsigned __int64 v18; // rsi
  __m128i v22; // xmm1
  unsigned __int64 v23; // r8
  unsigned __int64 v24; // rsi
  __m128 v25; // xmm2
  unsigned __int64 v26; // rdx
  unsigned __int64 v27; // rcx
  unsigned __int64 v28; // r8

  v11 = _mm_unpackhi_epi64((__m128i)0x30F9AuLL, (__m128i)0x30F9AuLL);
  v12 = -200602;
  LOBYTE(v12) = v11.m128i_i8[0] + 102;
  v13 = (unsigned __int64)&loc_140038ED2 + __CFADD__(v11.m128i_i8[0], 102) + v12;
  __asm { smsw    rcx }
  _RCX = _RCX >> 31;
  v15 = (__m128d)_mm_slli_si128(v11, 11);
  *(_QWORD *)&v15.m128d_f64[1] = _mm_shufflehi_epi16((__m128i)v15, 64).m128i_u64[0];
  v16 = (__m128i)((unsigned int)_mm_movemask_pd(v15) - _RCX);
  v17 = _mm_add_epi16(_mm_shuffle_epi32(v16, 222), v16);
  v18 = (_RCX | v17.m128i_i64[0]) >> 63;
  LOBYTE(_RCX) = 1;
  _R8 = __ROL1__(v18, 1);
  __asm { rcr     r8b, cl }
  v22 = _mm_srli_epi32(v17, 0x20u);
  LOBYTE(v18) = _R8;
  v23 = v22.m128i_i64[0] - v18;
  v24 = v13 & (v22.m128i_i64[0] - v18);
  if ( !__SETP__((unsigned int)_mm_movemask_epi8(_mm_slli_si128(v22, 8)) | 0x10LL, 0) )
    _RCX = v24;
  v25 = (__m128)_mm_sub_epi64(
                  _mm_unpackhi_epi64(
                    _mm_cmpeq_epi8(_mm_srli_si128((__m128i)0x2A425uLL, 10), (__m128i)v23),
                    (__m128i)v23),
                  (__m128i)v23);
  v26 = v25.m128_u64[0]
      & (_mm_sub_epi16(
           _mm_add_epi16(
             (__m128i)0x2A425uLL,
             _mm_sub_epi64((__m128i)((unsigned __int64)&loc_140032662 + 1), (__m128i)0x2A425uLL)),
           (__m128i)0x2A425uLL).m128i_u64[0]
       | (unsigned int)_mm_movemask_ps((__m128)_mm_shufflelo_epi16(_mm_slli_epi32(*(__m128i *)&a4, 0x20u), 93)));
  v27 = v26 | _RCX;
  v28 = (unsigned int)_mm_movemask_pd((__m128d)_mm_andnot_si128((__m128i)_mm_or_ps(v25, (__m128)v23), (__m128i)v23));
  LOBYTE(v26) = v28 & v26;
  if ( !__SETP__(v26 ^ 0x10, 0) )
    v28 = v27;
  __asm { jmp     r8 }
}


// === sub_140021960 @ 0x140021960 (size=0x786) ===
__int64 __fastcall sub_140021960(int *a1, int *a2, __int64 a3)
{
  __int64 result; // rax
  int v7; // ecx
  unsigned int v8; // edi
  unsigned int v9; // r15d
  unsigned int v10; // ebx
  unsigned int v11; // esi
  _BYTE v12[24]; // [rsp+78h] [rbp-90h] BYREF
  _BYTE v13[24]; // [rsp+90h] [rbp-78h] BYREF
  _BYTE v14[24]; // [rsp+A8h] [rbp-60h] BYREF
  _BYTE v15[24]; // [rsp+C0h] [rbp-48h] BYREF
  _BYTE v16[24]; // [rsp+D8h] [rbp-30h] BYREF
  _BYTE v17[24]; // [rsp+F0h] [rbp-18h] BYREF
  _BYTE v18[24]; // [rsp+108h] [rbp+0h] BYREF
  _BYTE v19[24]; // [rsp+120h] [rbp+18h] BYREF
  _BYTE v20[24]; // [rsp+138h] [rbp+30h] BYREF
  _BYTE v21[24]; // [rsp+150h] [rbp+48h] BYREF
  _BYTE v22[24]; // [rsp+168h] [rbp+60h] BYREF
  _BYTE v23[24]; // [rsp+180h] [rbp+78h] BYREF
  _BYTE v24[32]; // [rsp+198h] [rbp+90h] BYREF

  result = sub_14002382C(v24, v16, v14, v15, v21, v23, v18, v20, v22, v17, v19, v12, v13, 0);
  if ( (_DWORD)result == 0 )
  {
    v7 = *a1;
    if ( *a1 >= *a2 )
      v7 = *a2;
    v8 = v7 / 3;
    v9 = 28 * (v7 / 3);
    v10 = sub_1400249E0(a1, v9, v23);
    if ( v10 == 0 )
    {
      v10 = sub_14001F5A4(a1, v18);
      if ( v10 == 0 )
      {
        sub_140022CF0(v18, v8);
        v10 = sub_1400249E0(v18, v9, v18);
        if ( v10 == 0 )
        {
          v10 = sub_14001F5A4(a1, v20);
          if ( v10 == 0 )
          {
            v11 = 2 * v8;
            sub_140022CF0(v20, 2 * v8);
            v10 = sub_1400249E0(a2, v9, v22);
            if ( v10 == 0 )
            {
              v10 = sub_14001F5A4(a2, v17);
              if ( v10 == 0 )
              {
                sub_140022CF0(v17, v8);
                sub_1400249E0(v17, v9, v17);
                v10 = sub_14001F5A4(a2, v19);
                if ( v10 == 0 )
                {
                  sub_140022CF0(v19, v11);
                  v10 = sub_14001F978(v23, v22, v24);
                  if ( v10 == 0 )
                  {
                    v10 = sub_14001F978(v20, v19, v21);
                    if ( v10 == 0 )
                    {
                      v10 = sub_140023918(v23, v12);
                      if ( v10 == 0 )
                      {
                        v10 = sub_14001F888(v12, v18, v12);
                        if ( v10 == 0 )
                        {
                          v10 = sub_140023918(v12, v12);
                          if ( v10 == 0 )
                          {
                            v10 = sub_14001F888(v12, v20, v12);
                            if ( v10 == 0 )
                            {
                              v10 = sub_140023918(v22, v13);
                              if ( v10 == 0 )
                              {
                                v10 = sub_14001F888(v13, v17, v13);
                                if ( v10 == 0 )
                                {
                                  v10 = sub_140023918(v13, v13);
                                  if ( v10 == 0 )
                                  {
                                    v10 = sub_14001F888(v13, v19, v13);
                                    if ( v10 == 0 )
                                    {
                                      v10 = sub_14001F978(v12, v13, v16);
                                      if ( v10 == 0 )
                                      {
                                        v10 = sub_140023918(v20, v12);
                                        if ( v10 == 0 )
                                        {
                                          v10 = sub_14001F888(v12, v18, v12);
                                          if ( v10 == 0 )
                                          {
                                            v10 = sub_140023918(v12, v12);
                                            if ( v10 == 0 )
                                            {
                                              v10 = sub_14001F888(v12, v23, v12);
                                              if ( v10 == 0 )
                                              {
                                                v10 = sub_140023918(v19, v13);
                                                if ( v10 == 0 )
                                                {
                                                  v10 = sub_14001F888(v13, v17, v13);
                                                  if ( v10 == 0 )
                                                  {
                                                    v10 = sub_140023918(v13, v13);
                                                    if ( v10 == 0 )
                                                    {
                                                      v10 = sub_14001F888(v13, v22, v13);
                                                      if ( v10 == 0 )
                                                      {
                                                        v10 = sub_14001F978(v12, v13, v15);
                                                        if ( v10 == 0 )
                                                        {
                                                          v10 = sub_14001F888(v20, v18, v12);
                                                          if ( v10 == 0 )
                                                          {
                                                            v10 = sub_14001F888(v12, v23, v12);
                                                            if ( v10 == 0 )
                                                            {
                                                              v10 = sub_14001F888(v19, v17, v13);
                                                              if ( v10 == 0 )
                                                              {
                                                                v10 = sub_14001F888(v13, v22, v13);
                                                                if ( v10 == 0 )
                                                                {
                                                                  v10 = sub_14001F978(v12, v13, v14);
                                                                  if ( v10 == 0 )
                                                                  {
                                                                    v10 = sub_14001F904(v16, v21, v16);
                                                                    if ( v10 == 0 )
                                                                    {
                                                                      v10 = sub_14001F904(v15, v24, v15);
                                                                      if ( v10 == 0 )
                                                                      {
                                                                        v10 = sub_14001F61C(v16, v16);
                                                                        if ( v10 == 0 )
                                                                        {
                                                                          v10 = sub_14001F61C(v15, v15);
                                                                          if ( v10 == 0 )
                                                                          {
                                                                            v10 = sub_14001F904(v14, v24, v14);
                                                                            if ( v10 == 0 )
                                                                            {
                                                                              v10 = sub_14001F904(v14, v21, v14);
                                                                              if ( v10 == 0 )
                                                                              {
                                                                                v10 = sub_14001F904(v16, v14, v16);
                                                                                if ( v10 == 0 )
                                                                                {
                                                                                  v10 = sub_14001F904(v15, v14, v15);
                                                                                  if ( v10 == 0 )
                                                                                  {
                                                                                    v10 = sub_140020F2C(v24, 3, v12);
                                                                                    if ( v10 == 0 )
                                                                                    {
                                                                                      v10 = sub_14001F904(v16, v12, v16);
                                                                                      if ( v10 == 0 )
                                                                                      {
                                                                                        v10 = sub_140020F2C(v21, 3, v12);
                                                                                        if ( v10 == 0 )
                                                                                        {
                                                                                          v10 = sub_14001F904(
                                                                                                  v15,
                                                                                                  v12,
                                                                                                  v15);
                                                                                          if ( v10 == 0 )
                                                                                          {
                                                                                            v10 = sub_1400201D0(
                                                                                                    v14,
                                                                                                    3,
                                                                                                    v14);
                                                                                            if ( v10 == 0 )
                                                                                            {
                                                                                              v10 = sub_14001F904(v14, v16, v14);
                                                                                              if ( v10 == 0 )
                                                                                              {
                                                                                                v10 = sub_14001F904(v14, v15, v14);
                                                                                                if ( v10 == 0 )
                                                                                                {
                                                                                                  v10 = sub_14001F904(v16, v14, v16);
                                                                                                  if ( v10 == 0 )
                                                                                                  {
                                                                                                    v10 = sub_14001F904(v15, v14, v15);
                                                                                                    if ( v10 == 0 )
                                                                                                    {
                                                                                                      v10 = sub_140024AA4(v16, v16, 0);
                                                                                                      if ( v10 == 0 )
                                                                                                      {
                                                                                                        v10 = sub_140024AA4(v15, v15, 0);
                                                                                                        if ( v10 == 0 )
                                                                                                        {
                                                                                                          v10 = sub_1400210EC(v16, v8);
                                                                                                          if ( v10 == 0 )
                                                                                                          {
                                                                                                            v10 = sub_1400210EC(v14, v11);
                                                                                                            if ( v10 == 0 )
                                                                                                            {
                                                                                                              v10 = sub_1400210EC(v15, 3 * v8);
                                                                                                              if ( v10 == 0 )
                                                                                                              {
                                                                                                                v10 = sub_1400210EC(v21, 4 * v8);
                                                                                                                if ( v10 == 0 )
                                                                                                                {
                                                                                                                  v10 = sub_14001F888(v24, v16, a3);
                                                                                                                  if ( v10 == 0 )
                                                                                                                  {
                                                                                                                    v10 = sub_14001F888(v14, v15, v12);
                                                                                                                    if ( v10 == 0 )
                                                                                                                    {
                                                                                                                      v10 = sub_14001F888(v21, v12, v12);
                                                                                                                      if ( v10 == 0 )
                                                                                                                        v10 = sub_14001F888(v12, a3, a3);
                                                                                                                    }
                                                                                                                  }
                                                                                                                }
                                                                                                              }
                                                                                                            }
                                                                                                          }
                                                                                                        }
                                                                                                      }
                                                                                                    }
                                                                                                  }
                                                                                                }
                                                                                              }
                                                                                            }
                                                                                          }
                                                                                        }
                                                                                      }
                                                                                    }
                                                                                  }
                                                                                }
                                                                              }
                                                                            }
                                                                          }
                                                                        }
                                                                      }
                                                                    }
                                                                  }
                                                                }
                                                              }
                                                            }
                                                          }
                                                        }
                                                      }
                                                    }
                                                  }
                                                }
                                              }
                                            }
                                          }
                                        }
                                      }
                                    }
                                  }
                                }
                              }
                            }
                          }
                        }
                      }
                    }
                  }
                }
              }
            }
          }
        }
      }
    }
    sub_1400238A4(v24, v16, v14, v15, v21, v23, v18, v20, v22, v17, v19, v12, v13, 0);
    return v10;
  }
  return result;
}


// === sub_140010ED5 @ 0x140010ed5 (size=0x738) ===
// local variable allocation has failed, the output may be wrong!
void __fastcall sub_140010ED5(
        double a1,
        __int64 a2,
        __int64 a3,
        __int64 a4,
        int a5,
        int a6,
        int a7,
        int a8,
        int a9,
        int a10,
        char a11,
        int a12,
        char a13)
{
  unsigned int v13; // edi
  unsigned __int64 v14; // rax
  __m128i v16; // xmm0
  unsigned __int64 v17; // rbx
  __m128 v18; // xmm0
  unsigned __int64 v19; // rdi
  unsigned __int8 v20; // dl
  unsigned __int8 v21; // cf
  unsigned __int64 v22; // rax
  __m128 v23; // xmm1
  __m128 v24; // xmm0
  unsigned __int64 v25; // rbx
  __m128i v26; // xmm1
  unsigned __int64 v27; // xmm0_8
  unsigned __int64 v28; // rcx

  v13 = _mm_movemask_ps((__m128)_mm_srli_epi16(*(__m128i *)&a1, 0x40u));
  v14 = v13;
  LOBYTE(v14) = (char)v13 >> 1;
  if ( v13 & 1 | ((char)v13 >> 1 == 0) )
    v14 = (unsigned __int64)&loc_1400182E9 - 29664;
  __asm { smsw    rdi }
  _RDI >>= 31;
  v16 = (__m128i)_mm_andnot_ps(
                   (__m128)_mm_cmpgt_epi8(_mm_shufflehi_epi16((__m128i)_RDI, 32), (__m128i)_RDI),
                   (__m128)_RDI);
  v17 = ((unsigned __int64)-(__int64)_RDI | v16.m128i_i64[0]) >> 63;
  v18 = (__m128)_mm_shufflehi_epi16(_mm_srli_si128(v16, 14), 8);
  v19 = (unsigned int)_mm_movemask_ps(v18) - (__CFSHL__((unsigned int)_mm_movemask_pd((__m128d)v18), 1) + v17);
  v24 = (__m128)_mm_sub_epi16((__m128i)v18, (__m128i)v18);
  LODWORD(v17) = _mm_movemask_ps(v24);
  v20 = v17;
  LOWORD(v17) = v17 + 1;
  v21 = _bittestandreset((int *)&v17, v20);
  v22 = ((unsigned int)v17 - (v21 + v19)) & v14;
  v23 = (__m128)_mm_shufflehi_epi16((__m128i)v24, 64);
  v24.m128_u64[1] = v23.m128_u64[0];
  v25 = _mm_movemask_ps(v24) ^ 0x40u;
  if ( !__SETP__(v25, 0) )
    v25 = v22;
  v26 = (__m128i)_mm_or_ps(v23, v24);
  v27 = _mm_shufflehi_epi16(_mm_cmpeq_epi8(_mm_or_si128((__m128i)v24, v26), v26), 8).m128i_u64[0];
  v28 = (2 * (((unsigned __int64)&unk_14002AFC2 ^ 0x19F5E) & (unsigned __int64)&unk_14002AFC2)
       - ((v27 < 0x20)
        + ((unsigned __int64)&unk_14002AFC2 ^ 0x19F5E)))
      & v27;
  __asm { jmp     rax }
}


// === sub_14000F24A @ 0x14000f24a (size=0x6d5) ===
void __fastcall sub_14000F24A(unsigned __int64 a1)
{
  unsigned __int64 v2; // rax
  __m128i v3; // xmm0
  unsigned int v4; // ecx
  unsigned int v5; // edi
  __int64 v6; // rbx
  char v7; // of
  unsigned __int64 v8; // rdi
  __m128i v9; // xmm0
  unsigned __int64 v10; // rcx
  __m128d v11; // xmm0
  unsigned __int64 v12; // rax
  int v13; // edi
  __int64 v14; // r9
  __int128 v15; // xmm1

  __asm { smsw    rax }
  v2 = _RAX >> 31;
  v3 = (__m128i)a1;
  v4 = _mm_movemask_pd((__m128d)a1) >> 1;
  v5 = _mm_movemask_pd((__m128d)_mm_sub_epi32(v3, _mm_shufflehi_epi16(v3, 32)));
  v6 = v4 - (((unsigned __int8)v4 < (unsigned __int8)v5) + v2);
  v8 = v5 >> 8;
  if ( v7 | ((_DWORD)v8 == 0) )
    v8 = v6;
  v9.m128i_i64[1] = _mm_shufflelo_epi16((__m128i)v8, 16).m128i_i64[1];
  v9.m128i_i64[0] = 0;
  v10 = ((unsigned int)_mm_movemask_epi8(v9) + (v2 | v8)) >> 63;
  v11 = (__m128d)_mm_slli_epi32(v9, 0xB4u);
  v12 = (unsigned int)_mm_movemask_epi8((__m128i)v11) - (__CFSHL__(_mm_movemask_pd((__m128d)v8), 1) + v10);
  v13 = _byteswap_uint64((unsigned int)_mm_movemask_epi8((__m128i)v11));
  v14 = (unsigned int)_mm_movemask_pd(v11);
  LOBYTE(v14) = (_UNKNOWN *)((char *)&loc_14001F57E + 2) != (_UNKNOWN *)64768;
  v15 = (((_QWORD)&loc_14001F57E - 64766) * v14)
      & (-(__int64)v12 - ((((unsigned int)v12 & v13) < 0x20uLL) + (unsigned __int64)((unsigned int)v12 & v13)));
  __asm { jmp     rax }
}


// === sub_14001B058 @ 0x14001b058 (size=0x6bc) ===
__int64 __fastcall sub_14001B058(_QWORD *a1, _QWORD *a2, __int64 a3, __int64 a4)
{
  __int64 result; // rax
  unsigned int v9; // ebx
  __int64 v10; // r9
  __int64 v11; // [rsp+20h] [rbp-10h] BYREF
  __int64 v12; // [rsp+28h] [rbp-8h] BYREF

  result = ((__int64 (__fastcall *)(__int64 *, __int64 *, _QWORD, __int64))sub_14001A094)(&v11, &v12, 0, a4);
  if ( (_DWORD)result == 0 )
  {
    if ( a1 == a2
      || (v9 = ((__int64 (__fastcall *)(_QWORD, _QWORD))qword_14002C5A0)(*a1, *a2)) == 0
      && (v9 = ((__int64 (__fastcall *)(_QWORD, _QWORD))qword_14002C5A0)(a1[1], a2[1])) == 0
      && (v9 = ((__int64 (__fastcall *)(_QWORD, _QWORD))qword_14002C5A0)(a1[2], a2[2])) == 0 )
    {
      v9 = ((__int64 (__fastcall *)(_QWORD, __int64))qword_14002C648)(a2[2], v11);
      if ( v9 == 0 )
      {
        v9 = qword_14002C6A0(v11, a3, a4);
        if ( v9 == 0 )
        {
          v9 = qword_14002C638(a2[2], a2[1], a2[2]);
          if ( v9 == 0 )
          {
            v9 = qword_14002C6A0(a2[2], a3, a4);
            if ( v9 == 0 )
            {
              v9 = ((__int64 (__fastcall *)(_QWORD, _QWORD, _QWORD))qword_14002C618)(a2[2], a2[2], a2[2]);
              if ( v9 == 0
                && ((unsigned int)((__int64 (__fastcall *)(_QWORD, __int64))qword_14002C5C8)(a2[2], a3) == -1
                 || (v9 = qword_14002C628(a2[2], a3, a2[2])) == 0) )
              {
                v9 = qword_14002C628(*a2, v11, v12);
                if ( v9 == 0
                  && ((unsigned int)((__int64 (__fastcall *)(__int64, _QWORD))qword_14002C5D0)(v12, 0) != -1
                   || (v9 = ((__int64 (__fastcall *)(__int64, __int64, __int64))qword_14002C618)(v12, a3, v12)) == 0) )
                {
                  v9 = ((__int64 (__fastcall *)(__int64, _QWORD, __int64))qword_14002C618)(v11, *a2, v11);
                  if ( v9 == 0
                    && ((unsigned int)((__int64 (__fastcall *)(__int64, __int64))qword_14002C5C8)(v11, a3) == -1
                     || (v9 = qword_14002C628(v11, a3, v11)) == 0) )
                  {
                    v9 = qword_14002C638(v11, v12, v12);
                    if ( v9 == 0 )
                    {
                      v9 = qword_14002C6A0(v12, a3, a4);
                      if ( v9 == 0 )
                      {
                        v9 = ((__int64 (__fastcall *)(__int64, __int64, __int64))qword_14002C618)(v12, v12, v11);
                        if ( v9 == 0
                          && ((unsigned int)((__int64 (__fastcall *)(__int64, __int64))qword_14002C5C8)(v11, a3) == -1
                           || (v9 = qword_14002C628(v11, a3, v11)) == 0) )
                        {
                          v9 = ((__int64 (__fastcall *)(__int64, __int64, __int64))qword_14002C618)(v11, v12, v11);
                          if ( v9 == 0
                            && ((unsigned int)((__int64 (__fastcall *)(__int64, __int64))qword_14002C5C8)(v11, a3) == -1
                             || (v9 = qword_14002C628(v11, a3, v11)) == 0) )
                          {
                            v9 = ((__int64 (__fastcall *)(_QWORD, _QWORD, _QWORD))qword_14002C618)(a2[1], a2[1], a2[1]);
                            if ( v9 == 0
                              && ((unsigned int)((__int64 (__fastcall *)(_QWORD, __int64))qword_14002C5C8)(a2[1], a3) == -1
                               || (v9 = qword_14002C628(a2[1], a3, a2[1])) == 0) )
                            {
                              v9 = ((__int64 (__fastcall *)(_QWORD, _QWORD))qword_14002C648)(a2[1], a2[1]);
                              if ( v9 == 0 )
                              {
                                v9 = qword_14002C6A0(a2[1], a3, a4);
                                if ( v9 == 0 )
                                {
                                  v9 = ((__int64 (__fastcall *)(_QWORD, __int64))qword_14002C648)(a2[1], v12);
                                  if ( v9 == 0 )
                                  {
                                    v9 = qword_14002C6A0(v12, a3, a4);
                                    if ( v9 == 0
                                      && ((int)((__int64 (__fastcall *)(__int64))qword_14002C5C0)(v12) <= 0
                                       || (((__int64 (__fastcall *)(__int64, _QWORD))qword_14002C5B8)(v12, 0) & 1) == 0
                                       || (v9 = ((__int64 (__fastcall *)(__int64, __int64, __int64))qword_14002C618)(
                                                  v12,
                                                  a3,
                                                  v12)) == 0) )
                                    {
                                      v9 = ((__int64 (__fastcall *)(__int64, __int64))qword_14002C658)(v12, v12);
                                      if ( v9 == 0 )
                                      {
                                        v9 = qword_14002C638(a2[1], *a2, a2[1]);
                                        if ( v9 == 0 )
                                        {
                                          v9 = qword_14002C6A0(a2[1], a3, a4);
                                          if ( v9 == 0 )
                                          {
                                            v9 = ((__int64 (__fastcall *)(__int64, _QWORD))qword_14002C648)(v11, *a2);
                                            if ( v9 == 0 )
                                            {
                                              v9 = qword_14002C6A0(*a2, a3, a4);
                                              if ( v9 == 0 )
                                              {
                                                v9 = qword_14002C628(*a2, a2[1], *a2);
                                                if ( v9 == 0
                                                  && ((unsigned int)((__int64 (__fastcall *)(_QWORD, _QWORD))qword_14002C5D0)(
                                                                      *a2,
                                                                      0) != -1
                                                   || (v9 = ((__int64 (__fastcall *)(_QWORD, __int64, _QWORD))qword_14002C618)(
                                                              *a2,
                                                              a3,
                                                              *a2)) == 0) )
                                                {
                                                  v9 = qword_14002C628(*a2, a2[1], *a2);
                                                  if ( v9 == 0
                                                    && ((unsigned int)((__int64 (__fastcall *)(_QWORD, _QWORD))qword_14002C5D0)(
                                                                        *a2,
                                                                        0) != -1
                                                     || (v9 = ((__int64 (__fastcall *)(_QWORD, __int64, _QWORD))qword_14002C618)(
                                                                *a2,
                                                                a3,
                                                                *a2)) == 0) )
                                                  {
                                                    v9 = qword_14002C628(a2[1], *a2, a2[1]);
                                                    if ( v9 == 0
                                                      && ((unsigned int)((__int64 (__fastcall *)(_QWORD, _QWORD))qword_14002C5D0)(
                                                                          a2[1],
                                                                          0) != -1
                                                       || (v9 = ((__int64 (__fastcall *)(_QWORD, __int64, _QWORD))qword_14002C618)(
                                                                  a2[1],
                                                                  a3,
                                                                  a2[1])) == 0) )
                                                    {
                                                      v9 = qword_14002C638(a2[1], v11, a2[1]);
                                                      if ( v9 == 0 )
                                                      {
                                                        v9 = qword_14002C6A0(a2[1], a3, a4);
                                                        if ( v9 == 0 )
                                                        {
                                                          v9 = qword_14002C628(a2[1], v12, a2[1]);
                                                          if ( v9 == 0
                                                            && ((unsigned int)((__int64 (__fastcall *)(_QWORD, _QWORD))qword_14002C5D0)(
                                                                                a2[1],
                                                                                0) != -1
                                                             || (v9 = ((__int64 (__fastcall *)(_QWORD, __int64, _QWORD))qword_14002C618)(
                                                                        a2[1],
                                                                        a3,
                                                                        a2[1])) == 0) )
                                                          {
                                                            v9 = 0;
                                                          }
                                                        }
                                                      }
                                                    }
                                                  }
                                                }
                                              }
                                            }
                                          }
                                        }
                                      }
                                    }
                                  }
                                }
                              }
                            }
                          }
                        }
                      }
                    }
                  }
                }
              }
            }
          }
        }
      }
    }
    sub_14001A050(v11, v12, 0, v10, v11, v12);
    return v9;
  }
  return result;
}


// === sub_140004595 @ 0x140004595 (size=0x621) ===
void sub_140004595()
{
  int v0; // esi
  char v1; // cl
  unsigned int v2; // esi
  char *v3; // rcx
  __int64 v4; // rcx
  __m128i v6; // xmm1
  unsigned int v7; // esi
  __m128 v8; // xmm1
  __m128i v9; // xmm3
  unsigned __int64 v10; // rdx
  unsigned __int64 v11; // rsi
  __m128d v12; // xmm1
  __m128i v13; // xmm0
  unsigned __int64 v14; // r8
  unsigned __int64 v15; // rcx
  unsigned __int64 v16; // rsi
  unsigned __int64 v17; // rdx

  v0 = _mm_movemask_ps((__m128)_mm_cmpgt_epi8((__m128i)0x30B13uLL, _mm_shufflehi_epi16((__m128i)0x30B13uLL, 32)));
  v1 = v0;
  LOWORD(v0) = (__int16)v0 >> 1;
  v2 = (unsigned int)&loc_1400355A0 + 1 + (v1 & 1) + v0;
  v3 = (char *)v2;
  if ( __SETP__(v2, (unsigned __int8)&loc_1400355A0 + 1) )
    v3 = (char *)&loc_1400355A0 + 1;
  v4 = (__int64)&v3[((unsigned __int8)v2 < (unsigned __int8)((unsigned __int8)&loc_1400355A0 + 1)) - 199443];
  __asm { smsw    rdx }
  _RDX >>= 31;
  v6 = (__m128i)_mm_andnot_ps((__m128)_RDX, (__m128)_mm_shufflehi_epi16((__m128i)_RDX, 64));
  v7 = _mm_movemask_epi8(v6);
  v8 = (__m128)_mm_shufflehi_epi16(_mm_slli_si128(v6, 16), 8);
  v9 = (__m128i)((_RDX | ((unsigned int)_mm_movemask_ps(v8) + v7 - _RDX)) >> 63);
  v10 = _mm_sub_epi64(_mm_sub_epi16(_mm_shufflehi_epi16(v9, 16), v9), v9).m128i_u64[0];
  v11 = _mm_cmpeq_epi16(
          _mm_srl_epi16((__m128i)v8, _mm_shufflehi_epi16((__m128i)v8, 8)),
          _mm_srai_epi16((__m128i)0x10uLL, 8u)).m128i_u64[0]
      - v10;
  v12 = (__m128d)_mm_shufflehi_epi16((__m128i)(unsigned __int64)&loc_14000F036, 8);
  v13 = (__m128i)_mm_andnot_ps(
                   (__m128)0xA484uLL,
                   (__m128)_mm_cmpeq_epi32((__m128i)(unsigned __int64)&loc_14000F036, (__m128i)v12));
  v14 = v11 & _mm_add_epi64((__m128i)v12, v13).m128i_u64[0];
  *(_QWORD *)&v12.m128d_f64[1] = _mm_shufflehi_epi16(_mm_shufflehi_epi16((__m128i)(unsigned __int64)v4, 202), 32).m128i_i64[1];
  v12.m128d_f64[0] = 0.0;
  v15 = v4 & v10 ^ (unsigned int)_mm_movemask_pd(v12);
  v16 = v15 | v14 | (unsigned int)_mm_movemask_epi8(_mm_slli_si128(v13, 16));
  LODWORD(v14) = _mm_movemask_epi8((__m128i)_mm_andnot_ps((__m128)_mm_shufflehi_epi16((__m128i)v15, 160), (__m128)v15));
  v17 = (unsigned int)v14;
  LOWORD(v17) = v15 * v14;
  if ( is_mul_ok(v15, v14) )
    v17 = v16;
  __asm { jmp     rdx }
}


// === sub_14001C568 @ 0x14001c568 (size=0x604) ===
__int64 __fastcall sub_14001C568(_QWORD *a1, __int64 a2, _QWORD *a3, __int64 a4, _QWORD *a5, __int64 a6)
{
  unsigned int v11; // esi
  unsigned int v12; // eax
  unsigned int v13; // ebx
  __int64 v14; // rbx
  __int64 *v15; // rsi
  __int64 v16; // r12
  __int64 v17; // rax
  unsigned int v18; // ebx
  _QWORD *v19; // r14
  _QWORD *v20; // rsi
  unsigned int v21; // r14d
  __int64 *v22; // r15
  __int64 v23; // r13
  unsigned int i; // esi
  unsigned __int8 *v25; // r8
  int v26; // r14d
  unsigned __int8 *v27; // r9
  int v28; // r13d
  _QWORD *v29; // rsi
  __int64 v30; // r15
  unsigned int v31; // ecx
  unsigned int v32; // edx
  unsigned int v33; // eax
  unsigned int v34; // r9d
  unsigned int v35; // r11d
  unsigned int v36; // r10d
  __int64 v37; // rax
  _QWORD *v38; // rsi
  __int64 *v39; // rdi
  __int64 *v40; // rdi
  __int64 v41; // [rsp+30h] [rbp-D0h] BYREF
  __int64 v42; // [rsp+38h] [rbp-C8h] BYREF
  unsigned int v43; // [rsp+40h] [rbp-C0h]
  unsigned int v44; // [rsp+44h] [rbp-BCh]
  _QWORD *v45; // [rsp+48h] [rbp-B8h]
  unsigned __int8 *v46; // [rsp+50h] [rbp-B0h]
  unsigned __int8 *v47; // [rsp+58h] [rbp-A8h]
  unsigned int v48; // [rsp+60h] [rbp-A0h]
  unsigned int v49; // [rsp+64h] [rbp-9Ch]
  unsigned int v50; // [rsp+68h] [rbp-98h]
  unsigned int v51; // [rsp+6Ch] [rbp-94h]
  unsigned int v52; // [rsp+70h] [rbp-90h]
  __int64 v53; // [rsp+80h] [rbp-80h] BYREF
  _QWORD *v54; // [rsp+88h] [rbp-78h] BYREF
  __int64 v55; // [rsp+90h] [rbp-70h]
  __int64 v56; // [rsp+98h] [rbp-68h]
  _QWORD *v57; // [rsp+A0h] [rbp-60h]
  __int64 v58; // [rsp+C0h] [rbp-40h]
  __int64 v59; // [rsp+E0h] [rbp-20h]

  v45 = a5;
  v46 = (unsigned __int8 *)sub_140010D90(1, 256);
  if ( v46 == nullptr )
    return 13;
  v47 = (unsigned __int8 *)sub_140010D90(1, 256);
  if ( v47 == nullptr )
  {
    sub_140010DD8(v46);
    return 13;
  }
  v11 = ((__int64 (__fastcall *)(__int64))qword_14002C600)(a2);
  v12 = ((__int64 (__fastcall *)(__int64))qword_14002C600)(a4);
  v13 = v12;
  if ( v11 > v12 )
    v12 = v11;
  v48 = v12;
  if ( v11 > 0x100 || v13 > 0x100 )
  {
    v18 = 16;
  }
  else
  {
    _mm_lfence();
    ((void (__fastcall *)(__int64, unsigned __int8 *))qword_14002C608)(a2, &v46[v12 - v11]);
    ((void (__fastcall *)(__int64, unsigned __int8 *))qword_14002C608)(a4, &v47[v48 - v13]);
    v14 = 0;
    v15 = &v53;
    v16 = 16;
    do
    {
      v17 = sub_14001F284();
      *v15 = v17;
      if ( v17 == 0 )
      {
        if ( (_DWORD)v14 != 0 )
        {
          v40 = &v53;
          do
          {
            sub_14001F254(*v40++);
            --v14;
          }
          while ( v14 != 0 );
        }
        v18 = 13;
        goto LABEL_62;
      }
      v14 = (unsigned int)(v14 + 1);
      ++v15;
    }
    while ( (unsigned int)v14 < 0x10 );
    v18 = ((__int64 (__fastcall *)(__int64, __int64 *))qword_14002C690)(a6, &v41);
    if ( v18 == 0 )
    {
      v18 = ((__int64 (__fastcall *)(__int64 *))qword_14002C580)(&v42);
      if ( v18 == 0 )
      {
        v18 = ((__int64 (__fastcall *)(__int64, __int64))qword_14002C698)(v42, a6);
        if ( v18 == 0 )
        {
          v19 = v54;
          v18 = ((__int64 (__fastcall *)(_QWORD, __int64, __int64, _QWORD))qword_14002C678)(*a1, v42, a6, *v54);
          if ( v18 == 0 )
          {
            v18 = ((__int64 (__fastcall *)(_QWORD, __int64, __int64, _QWORD))qword_14002C678)(a1[1], v42, a6, v19[1]);
            if ( v18 == 0 )
            {
              v18 = ((__int64 (__fastcall *)(_QWORD, __int64, __int64, _QWORD))qword_14002C678)(a1[2], v42, a6, v19[2]);
              if ( v18 == 0 )
              {
                v20 = v57;
                v18 = ((__int64 (__fastcall *)(_QWORD, __int64, __int64, _QWORD))qword_14002C678)(*a3, v42, a6, *v57);
                if ( v18 == 0 )
                {
                  v18 = ((__int64 (__fastcall *)(_QWORD, __int64, __int64, _QWORD))qword_14002C678)(
                          a3[1],
                          v42,
                          a6,
                          v20[1]);
                  if ( v18 == 0 )
                  {
                    v18 = ((__int64 (__fastcall *)(_QWORD, __int64, __int64, _QWORD))qword_14002C678)(
                            a3[2],
                            v42,
                            a6,
                            v20[2]);
                    if ( v18 == 0 )
                    {
                      v18 = ((__int64 (__fastcall *)(_QWORD *, __int64, __int64, __int64))qword_14002C6D0)(
                              v19,
                              v55,
                              a6,
                              v41);
                      if ( v18 == 0 )
                      {
                        v18 = ((__int64 (__fastcall *)(_QWORD *, __int64, __int64, __int64, __int64))qword_14002C6C8)(
                                v19,
                                v55,
                                v56,
                                a6,
                                v41);
                        if ( v18 == 0 )
                        {
                          v18 = ((__int64 (__fastcall *)(_QWORD *, __int64, __int64, __int64))qword_14002C6D0)(
                                  v20,
                                  v58,
                                  a6,
                                  v41);
                          if ( v18 == 0 )
                          {
                            v18 = ((__int64 (__fastcall *)(_QWORD *, __int64, __int64, __int64, __int64))qword_14002C6C8)(
                                    v20,
                                    v58,
                                    v59,
                                    a6,
                                    v41);
                            if ( v18 == 0 )
                            {
                              v21 = 1;
                              v22 = (__int64 *)&v54;
                              do
                              {
                                v23 = *v22;
                                for ( i = 1; i < 4; ++i )
                                {
                                  v18 = ((__int64 (__fastcall *)(__int64, _QWORD, _QWORD, __int64, __int64))qword_14002C6C8)(
                                          v23,
                                          *(&v53 + 4 * i),
                                          *(&v53 + 4 * i + v21),
                                          a6,
                                          v41);
                                  if ( v18 != 0 )
                                    goto LABEL_52;
                                }
                                ++v21;
                                ++v22;
                              }
                              while ( v21 < 4 );
                              v25 = v46;
                              v26 = 3;
                              v27 = v47;
                              v28 = 1;
                              v29 = v45;
                              v30 = 0;
                              v31 = *v46;
                              v32 = *v47;
                              while ( 1 )
                              {
                                if ( ++v26 == 4 )
                                {
                                  if ( (_DWORD)v30 == v48 )
                                  {
                                    v18 = sub_14001CB6C(v29, a6, v41);
                                    break;
                                  }
                                  v31 = v25[v30];
                                  v26 = 0;
                                  v32 = v27[v30];
                                  v30 = (unsigned int)(v30 + 1);
                                }
                                v33 = v31;
                                v51 = v32;
                                v52 = v31;
                                v34 = v31 >> 6;
                                v35 = v32;
                                v36 = v32 >> 6;
                                v25 = (unsigned __int8 *)v32;
                                v49 = v31 >> 6;
                                v50 = v32 >> 6;
                                v31 = 4 * (v31 & 0x3F);
                                v32 = 4 * (v32 & 0x3F);
                                v43 = v31;
                                v44 = v32;
                                if ( v33 >= 0x40 || (unsigned int)v25 >= 0x40 || (v25 = v46, v28 != 1) )
                                {
                                  if ( v28 == 0 )
                                  {
                                    v18 = ((__int64 (__fastcall *)(_QWORD *, _QWORD *, __int64, __int64))qword_14002C6D0)(
                                            v29,
                                            v29,
                                            a6,
                                            v41);
                                    if ( v18 != 0 )
                                      break;
                                    v18 = ((__int64 (__fastcall *)(_QWORD *, _QWORD *, __int64, __int64))qword_14002C6D0)(
                                            v29,
                                            v29,
                                            a6,
                                            v41);
                                    if ( v18 != 0 )
                                      break;
                                    v31 = v43;
                                    v32 = v44;
                                    v34 = v49;
                                    v36 = v50;
                                    v35 = v51;
                                  }
                                  if ( v52 >= 0x40 || (v25 = v46, v35 >= 0x40) )
                                  {
                                    v37 = v34 + 4 * v36;
                                    v38 = (_QWORD *)*(&v53 + v37);
                                    if ( v28 == 1 )
                                    {
                                      v28 = 0;
                                      v18 = ((__int64 (__fastcall *)(_QWORD, _QWORD, unsigned __int8 *))qword_14002C5A0)(
                                              *v38,
                                              *v45,
                                              v25);
                                      if ( v18 != 0 )
                                        break;
                                      v18 = ((__int64 (__fastcall *)(_QWORD, _QWORD))qword_14002C5A0)(v38[1], v45[1]);
                                      if ( v18 != 0 )
                                        break;
                                      v18 = ((__int64 (__fastcall *)(_QWORD, _QWORD))qword_14002C5A0)(v38[2], v45[2]);
                                      if ( v18 != 0 )
                                        break;
                                      v29 = v45;
                                    }
                                    else
                                    {
                                      v29 = v45;
                                      v18 = ((__int64 (__fastcall *)(_QWORD *, _QWORD, _QWORD *, __int64, __int64))qword_14002C6C8)(
                                              v45,
                                              *(&v53 + v37),
                                              v45,
                                              a6,
                                              v41);
                                      if ( v18 != 0 )
                                        break;
                                    }
                                    v25 = v46;
                                    v32 = v44;
                                    v31 = v43;
                                  }
                                }
                                v27 = v47;
                              }
                            }
                          }
                        }
                      }
                    }
                  }
                }
              }
            }
          }
        }
LABEL_52:
        ((void (__fastcall *)(__int64))qword_14002C590)(v42);
      }
      ((void (__fastcall *)(__int64))qword_14002C6A8)(v41);
    }
    v39 = &v53;
    do
    {
      sub_14001F254(*v39++);
      --v16;
    }
    while ( v16 != 0 );
  }
LABEL_62:
  sub_140010DD8(v46);
  sub_140010DD8(v47);
  return v18;
}


// === sub_140004E25 @ 0x140004e25 (size=0x5ab) ===
void __fastcall __noreturn sub_140004E25(
        __int64 a1,
        __int64 a2,
        __int64 a3,
        __int64 a4,
        int a5,
        int a6,
        int a7,
        int a8,
        int a9,
        int a10,
        int a11,
        int a12,
        char a13)
{
  while ( 1 )
    __asm { smsw    rax }
}


// === sub_140022604 @ 0x140022604 (size=0x5a7) ===
__int64 __fastcall sub_140022604(_DWORD *a1, __int64 a2)
{
  __int64 result; // rax
  unsigned int v5; // edi
  unsigned int v6; // ebx
  _QWORD v7[3]; // [rsp+58h] [rbp-B0h] BYREF
  _BYTE v8[24]; // [rsp+70h] [rbp-98h] BYREF
  _BYTE v9[24]; // [rsp+88h] [rbp-80h] BYREF
  _BYTE v10[24]; // [rsp+A0h] [rbp-68h] BYREF
  _BYTE v11[24]; // [rsp+B8h] [rbp-50h] BYREF
  _BYTE v12[24]; // [rsp+D0h] [rbp-38h] BYREF
  _BYTE v13[24]; // [rsp+E8h] [rbp-20h] BYREF
  _BYTE v14[24]; // [rsp+100h] [rbp-8h] BYREF
  _BYTE v15[32]; // [rsp+118h] [rbp+10h] BYREF

  result = ((__int64 (__fastcall *)(_BYTE *, _BYTE *, _BYTE *, _BYTE *, _BYTE *, _BYTE *, _BYTE *, _BYTE *, _QWORD *, _QWORD, _QWORD, _QWORD, _QWORD))sub_14002382C)(
             v15,
             v10,
             v8,
             v9,
             v13,
             v14,
             v11,
             v12,
             v7,
             0,
             v7[0],
             v7[1],
             v7[2]);
  if ( (_DWORD)result == 0 )
  {
    v5 = *a1 / 3;
    v6 = sub_1400249E0(a1, 28 * v5, v14);
    if ( v6 == 0 )
    {
      v6 = sub_14001F5A4(a1, v11);
      if ( v6 == 0 )
      {
        sub_140022CF0(v11, v5);
        v6 = sub_1400249E0(v11, 28 * v5, v11);
        if ( v6 == 0 )
        {
          v6 = sub_14001F5A4(a1, v12);
          if ( v6 == 0 )
          {
            sub_140022CF0(v12, 2 * v5);
            v6 = sub_14001FA28(v14, v15);
            if ( v6 == 0 )
            {
              v6 = sub_14001FA28(v12, v13);
              if ( v6 == 0 )
              {
                v6 = sub_140023918(v14, v7);
                if ( v6 == 0 )
                {
                  v6 = sub_14001F888(v7, v11, v7);
                  if ( v6 == 0 )
                  {
                    v6 = sub_140023918(v7, v7);
                    if ( v6 == 0 )
                    {
                      v6 = sub_14001F888(v7, v12, v7);
                      if ( v6 == 0 )
                      {
                        v6 = sub_14001FA28(v7, v10);
                        if ( v6 == 0 )
                        {
                          v6 = sub_140023918(v12, v7);
                          if ( v6 == 0 )
                          {
                            v6 = sub_14001F888(v7, v11, v7);
                            if ( v6 == 0 )
                            {
                              v6 = sub_140023918(v7, v7);
                              if ( v6 == 0 )
                              {
                                v6 = sub_14001F888(v7, v14, v7);
                                if ( v6 == 0 )
                                {
                                  v6 = sub_14001FA28(v7, v9);
                                  if ( v6 == 0 )
                                  {
                                    v6 = sub_14001F888(v12, v11, v7);
                                    if ( v6 == 0 )
                                    {
                                      v6 = sub_14001F888(v7, v14, v7);
                                      if ( v6 == 0 )
                                      {
                                        v6 = sub_14001FA28(v7, v8);
                                        if ( v6 == 0 )
                                        {
                                          v6 = sub_14001F904(v10, v13, v10);
                                          if ( v6 == 0 )
                                          {
                                            v6 = sub_14001F904(v9, v15, v9);
                                            if ( v6 == 0 )
                                            {
                                              v6 = sub_14001F61C(v10, v10);
                                              if ( v6 == 0 )
                                              {
                                                v6 = sub_14001F61C(v9, v9);
                                                if ( v6 == 0 )
                                                {
                                                  v6 = sub_14001F904(v8, v15, v8);
                                                  if ( v6 == 0 )
                                                  {
                                                    v6 = sub_14001F904(v8, v13, v8);
                                                    if ( v6 == 0 )
                                                    {
                                                      v6 = sub_14001F904(v10, v8, v10);
                                                      if ( v6 == 0 )
                                                      {
                                                        v6 = sub_14001F904(v9, v8, v9);
                                                        if ( v6 == 0 )
                                                        {
                                                          v6 = sub_140020F2C(v15, 3, v7);
                                                          if ( v6 == 0 )
                                                          {
                                                            v6 = sub_14001F904(v10, v7, v10);
                                                            if ( v6 == 0 )
                                                            {
                                                              v6 = sub_140020F2C(v13, 3, v7);
                                                              if ( v6 == 0 )
                                                              {
                                                                v6 = sub_14001F904(v9, v7, v9);
                                                                if ( v6 == 0 )
                                                                {
                                                                  v6 = sub_1400201D0(v8, 3, v8);
                                                                  if ( v6 == 0 )
                                                                  {
                                                                    v6 = sub_14001F904(v8, v10, v8);
                                                                    if ( v6 == 0 )
                                                                    {
                                                                      v6 = sub_14001F904(v8, v9, v8);
                                                                      if ( v6 == 0 )
                                                                      {
                                                                        v6 = sub_14001F904(v10, v8, v10);
                                                                        if ( v6 == 0 )
                                                                        {
                                                                          v6 = sub_14001F904(v9, v8, v9);
                                                                          if ( v6 == 0 )
                                                                          {
                                                                            v6 = sub_140024AA4(v10, v10, 0);
                                                                            if ( v6 == 0 )
                                                                            {
                                                                              v6 = sub_140024AA4(v9, v9, 0);
                                                                              if ( v6 == 0 )
                                                                              {
                                                                                v6 = sub_1400210EC(v10, v5);
                                                                                if ( v6 == 0 )
                                                                                {
                                                                                  v6 = sub_1400210EC(v8, 2 * v5);
                                                                                  if ( v6 == 0 )
                                                                                  {
                                                                                    v6 = sub_1400210EC(v9, 3 * v5);
                                                                                    if ( v6 == 0 )
                                                                                    {
                                                                                      v6 = sub_1400210EC(v13, 4 * v5);
                                                                                      if ( v6 == 0 )
                                                                                      {
                                                                                        v6 = sub_14001F888(v15, v10, a2);
                                                                                        if ( v6 == 0 )
                                                                                        {
                                                                                          v6 = sub_14001F888(v8, v9, v7);
                                                                                          if ( v6 == 0 )
                                                                                          {
                                                                                            v6 = sub_14001F888(
                                                                                                   v13,
                                                                                                   v7,
                                                                                                   v7);
                                                                                            if ( v6 == 0 )
                                                                                              v6 = sub_14001F888(
                                                                                                     v7,
                                                                                                     a2,
                                                                                                     a2);
                                                                                          }
                                                                                        }
                                                                                      }
                                                                                    }
                                                                                  }
                                                                                }
                                                                              }
                                                                            }
                                                                          }
                                                                        }
                                                                      }
                                                                    }
                                                                  }
                                                                }
                                                              }
                                                            }
                                                          }
                                                        }
                                                      }
                                                    }
                                                  }
                                                }
                                              }
                                            }
                                          }
                                        }
                                      }
                                    }
                                  }
                                }
                              }
                            }
                          }
                        }
                      }
                    }
                  }
                }
              }
            }
          }
        }
      }
    }
    ((void (__fastcall *)(_BYTE *, _BYTE *, _BYTE *, _BYTE *, _BYTE *, _BYTE *, _BYTE *, _BYTE *, _QWORD *, _QWORD))sub_1400238A4)(
      v15,
      v10,
      v8,
      v9,
      v13,
      v14,
      v11,
      v12,
      v7,
      0);
    return v6;
  }
  return result;
}


// === sub_140023CD0 @ 0x140023cd0 (size=0x5a3) ===
// positive sp value has been detected, the output may be wrong!
__int64 __fastcall sub_140023CD0(_QWORD *a1, _DWORD *a2, int *a3, __int64 a4, __int64 a5)
{
  _QWORD *v5; // r14
  int v7; // eax
  int v8; // esi
  __int64 result; // rax
  int v10; // edi
  int v11; // ebx
  int v12; // r15d
  unsigned int v13; // r14d
  unsigned int v14; // ebx
  __int64 (__fastcall *v15)(); // r13
  __int64 v16; // rbx
  _QWORD *v17; // rsi
  unsigned int v18; // eax
  int v19; // r14d
  int v20; // r14d
  int v21; // r15d
  _DWORD *v22; // rdx
  int v23; // r13d
  __int64 v24; // r9
  int v25; // r14d
  __int64 v26; // r8
  int v27; // eax
  _QWORD *v28; // rcx
  int v29; // r15d
  __int64 v30; // rax
  int v31; // edx
  int v32; // edx
  __int64 (__fastcall *v33)(); // r13
  int v34; // r14d
  bool v35; // zf
  __int64 (__fastcall *v36)(); // r13
  int v37; // esi
  int v38; // [rsp+20h] [rbp-E0h]
  unsigned int v39; // [rsp+24h] [rbp-DCh] BYREF
  __int64 (__fastcall *v40)(); // [rsp+28h] [rbp-D8h]
  _QWORD *v41; // [rsp+30h] [rbp-D0h]
  int v42; // [rsp+38h] [rbp-C8h]
  _BYTE v43[24]; // [rsp+40h] [rbp-C0h] BYREF
  unsigned int v44; // [rsp+58h] [rbp-A8h]
  _DWORD *v45; // [rsp+60h] [rbp-A0h]
  __int64 v46; // [rsp+68h] [rbp-98h]
  _QWORD v47[3]; // [rsp+70h] [rbp-90h] BYREF
  _BYTE v48[6120]; // [rsp+88h] [rbp-78h] BYREF

  v5 = a1;
  v41 = a1;
  v46 = a4;
  v45 = a2;
  v7 = ((__int64 (__fastcall *)(_DWORD *))sub_140020BBC)(a2);
  if ( v7 > 7 )
  {
    if ( v7 > 36 )
    {
      if ( v7 > 140 )
      {
        if ( v7 > 450 )
        {
          if ( v7 > 1303 )
            v8 = (v7 > 3529) + 7;
          else
            v8 = 6;
        }
        else
        {
          v8 = 5;
        }
      }
      else
      {
        v8 = 4;
      }
    }
    else
    {
      v8 = 3;
    }
  }
  else
  {
    v8 = 2;
  }
  result = ((__int64 (__fastcall *)(_BYTE *))sub_14001F430)(v48);
  if ( (_DWORD)result == 0 )
  {
    v10 = 1 << (v8 - 1);
    v11 = v10;
    v12 = 1 << v8;
    v38 = 1 << v8;
    if ( v10 >= 1 << v8 )
      goto LABEL_17;
    do
    {
      v13 = ((__int64 (__fastcall *)(_QWORD *))sub_14001F430)(&v47[3 * v11]);
      if ( v13 != 0 )
      {
        if ( v10 < v11 )
        {
          v16 = (unsigned int)(v11 - v10);
          v17 = &v47[3 * v10];
          do
          {
            ((void (__fastcall *)(_QWORD *))sub_14001F4B4)(v17);
            v17 += 3;
            --v16;
          }
          while ( v16 != 0 );
        }
        ((void (__fastcall *)(_BYTE *))sub_14001F4B4)(v48);
        return v13;
      }
      ++v11;
    }
    while ( v11 < v12 );
    v5 = v41;
LABEL_17:
    if ( (_DWORD)a5 != 0 )
    {
      if ( (_DWORD)a5 == 1 )
      {
        ((void (__fastcall *)(int *, unsigned int *))sub_140024B88)(a3, &v39);
        v15 = sub_140024B98;
        goto LABEL_31;
      }
      v14 = ((__int64 (__fastcall *)(int *, unsigned int *))sub_140024C88)(a3, &v39);
      if ( v14 == 0 )
      {
        v15 = sub_140024D04;
        goto LABEL_31;
      }
    }
    else
    {
      v14 = ((__int64 (__fastcall *)(int *, unsigned int *))sub_1400206FC)(a3, &v39);
      if ( v14 == 0 )
      {
        v15 = 2 * *a3 >= 511 || *a3 >= 256 ? sub_140020818 : (__int64 (__fastcall *)())&sub_1400239C8;
LABEL_31:
        v40 = v15;
        v14 = ((__int64 (__fastcall *)(_BYTE *))sub_14001F430)(v43);
        if ( v14 == 0 )
        {
          if ( (_DWORD)a5 != 0 )
          {
            ((void (__fastcall *)(_BYTE *, __int64))sub_1400238E0)(v43, 1);
            v18 = ((__int64 (__fastcall *)(_QWORD *, int *, _BYTE *))sub_140023060)(v5, a3, v48);
          }
          else
          {
            v14 = ((__int64 (__fastcall *)(_BYTE *, int *))sub_14002075C)(v43, a3);
            if ( v14 != 0 )
              goto LABEL_80;
            v18 = ((__int64 (__fastcall *)(_QWORD *, _BYTE *, int *, _BYTE *))sub_14002038C)(v5, v43, a3, v48);
          }
          v14 = v18;
          if ( v18 == 0 )
          {
            v14 = sub_14001F5A4(v48, &v47[3 * v10]);
            if ( v14 != 0 )
              goto LABEL_79;
            v19 = 0;
            _mm_lfence();
            do
            {
              v14 = sub_14001FA28(&v47[3 * v10], &v47[3 * v10]);
              if ( v14 != 0 )
                goto LABEL_79;
              v14 = ((__int64 (__fastcall *)(_QWORD *, int *, _QWORD))v15)(&v47[3 * v10], a3, v39);
              if ( v14 != 0 )
                goto LABEL_79;
              ++v19;
            }
            while ( v19 < v8 - 1 );
            v20 = v10 + 1;
            if ( v10 + 1 < v38 )
            {
              v21 = 1 << (v8 - 1);
              do
              {
                v41 = &v47[3 * v20];
                v14 = sub_14001F978(&v47[3 * v21], v48, v41);
                if ( v14 != 0 )
                  goto LABEL_79;
                v14 = ((__int64 (__fastcall *)(_QWORD *, int *, _QWORD))v15)(v41, a3, v39);
                if ( v14 != 0 )
                  goto LABEL_79;
                ++v20;
                ++v21;
              }
              while ( v20 < v38 );
            }
            v22 = v45;
            v23 = 0;
            v24 = 0;
            v25 = 0;
            LODWORD(v26) = 1;
            v27 = *v45 - 1;
            v28 = (_QWORD *)v27;
            v29 = 0;
            v41 = (_QWORD *)v27;
            while ( 1 )
            {
LABEL_49:
              v26 = (unsigned int)(v26 - 1);
              v42 = v26;
              if ( (_DWORD)v26 == 0 )
              {
                if ( v28 == (_QWORD *)-1LL )
                {
                  v35 = v23 == 2;
                  v36 = v40;
                  if ( v35 && v25 > 0 )
                  {
                    v37 = 0;
                    while ( 1 )
                    {
                      v14 = sub_14001FA28(v43, v43);
                      if ( v14 != 0 )
                        break;
                      v14 = ((__int64 (__fastcall *)(_BYTE *, int *, _QWORD))v36)(v43, a3, v39);
                      if ( v14 != 0 )
                        break;
                      v29 *= 2;
                      if ( (v29 & v38) != 0 )
                      {
                        v14 = sub_14001F978(v43, v48, v43);
                        if ( v14 != 0 )
                          break;
                        v14 = ((__int64 (__fastcall *)(_BYTE *, int *, _QWORD))v36)(v43, a3, v39);
                        if ( v14 != 0 )
                          break;
                      }
                      if ( ++v37 >= v25 )
                        goto LABEL_76;
                    }
                  }
                  else
                  {
LABEL_76:
                    if ( (_DWORD)a5 != 0
                      || (v14 = ((__int64 (__fastcall *)(_BYTE *, int *, _QWORD, __int64))v36)(v43, a3, v39, v24)) == 0 )
                    {
                      ((void (__fastcall *)(_BYTE *, __int64, __int64, __int64))sub_140022BAC)(v43, v46, v26, v24);
                      v14 = 0;
                    }
                  }
LABEL_79:
                  v12 = v38;
                  goto LABEL_80;
                }
                v30 = *((_QWORD *)v22 + 2);
                LODWORD(v26) = 28;
                v42 = 28;
                LODWORD(v24) = *(_DWORD *)(v30 + 4LL * (_QWORD)v28);
                v28 = (_QWORD *)((char *)v28 - 1);
                v41 = v28;
              }
              v31 = v24;
              v24 = (unsigned int)(2 * v24);
              v32 = (v31 & 0x8000000) != 0;
              v44 = v24;
              if ( v23 == 0 && v32 == 0 )
                goto LABEL_48;
              if ( v23 == 1 && v32 == 0 )
                break;
              ++v25;
              v23 = 2;
              v28 = v41;
              v29 |= v32 << (v8 - v25);
              v22 = v45;
              if ( v25 == v8 )
              {
                v33 = v40;
                v34 = 0;
                while ( 1 )
                {
                  v14 = sub_14001FA28(v43, v43);
                  if ( v14 != 0 )
                    goto LABEL_79;
                  v14 = ((__int64 (__fastcall *)(_BYTE *, int *, _QWORD))v33)(v43, a3, v39);
                  if ( v14 != 0 )
                    goto LABEL_79;
                  if ( ++v34 >= v8 )
                  {
                    v14 = sub_14001F978(v43, &v47[3 * v29], v43);
                    if ( v14 == 0 )
                    {
                      v14 = ((__int64 (__fastcall *)(_BYTE *, int *, _QWORD))v33)(v43, a3, v39);
                      if ( v14 == 0 )
                      {
                        v25 = 0;
                        v23 = 1;
                        v29 = 0;
                        goto LABEL_58;
                      }
                    }
                    goto LABEL_79;
                  }
                }
              }
            }
            v14 = sub_14001FA28(v43, v43);
            if ( v14 != 0 )
              goto LABEL_79;
            v14 = ((__int64 (__fastcall *)(_BYTE *, int *, _QWORD))v40)(v43, a3, v39);
            if ( v14 != 0 )
              goto LABEL_79;
LABEL_58:
            v28 = v41;
            LODWORD(v26) = v42;
            v24 = v44;
LABEL_48:
            v22 = v45;
            goto LABEL_49;
          }
LABEL_80:
          ((void (__fastcall *)(_BYTE *))sub_14001F4B4)(v43);
        }
      }
    }
    ((void (__fastcall *)(_BYTE *))sub_14001F4B4)(v48);
    while ( v10 < v12 )
      ((void (__fastcall *)(_QWORD *))sub_14001F4B4)(&v47[3 * v10++]);
    return v14;
  }
  return result;
}


// === sub_140016871 @ 0x140016871 (size=0x584) ===
void __fastcall sub_140016871()
{
  __m128i v0; // xmm7
  unsigned __int64 v2; // rax
  __m128d v3; // xmm8
  unsigned __int64 v4; // rcx
  unsigned __int64 v5; // rdx
  bool v6; // cc
  unsigned __int64 v7; // rdx
  unsigned __int64 v8; // xmm7_8
  __m128 v9; // xmm6
  unsigned int v10; // ecx
  unsigned __int64 v11; // rcx
  unsigned int v12; // edx
  unsigned __int64 v13; // rax
  __m128d v14; // xmm6
  unsigned __int64 v15; // rdx
  __m128i v16; // xmm7
  unsigned __int64 v17; // rbp
  __m128 v18; // xmm7
  unsigned __int64 v19; // rcx
  unsigned __int64 v20; // rax
  __m128i v21; // xmm6
  char v22; // of

  __asm { smsw    rax }
  v2 = _RAX >> 31;
  *(_QWORD *)&v3.m128d_f64[0] = _mm_shuffle_epi32((__m128i)v2, 8).m128i_u64[0];
  *(_QWORD *)&v3.m128d_f64[1] = _mm_srli_si128(v0, 9).m128i_u64[0];
  v4 = v2;
  v5 = (unsigned int)_mm_movemask_pd(v3);
  v6 = v5 <= v2;
  v7 = v5 - v2;
  if ( v6 )
    v4 = v7;
  v8 = _mm_xor_si128(_mm_andnot_si128((__m128i)v4, (__m128i)v2), (__m128i)v4).m128i_u64[0];
  v9 = (__m128)_mm_srli_epi64((__m128i)v4, 0x40u);
  v10 = _mm_movemask_ps(v9);
  v11 = (v10 >> 1) - ((v10 & 1) + (v8 >> 63));
  v12 = _mm_movemask_pd((__m128d)_mm_shufflelo_epi16(_mm_slli_epi16((__m128i)v9, 0x10u), 16));
  v13 = v11
      & ((unsigned __int64)&loc_140037AC1 + v12 - 135385)
      ^ (unsigned int)_mm_movemask_epi8(
                        _mm_shufflelo_epi16(
                          _mm_srli_si128((__m128i)((unsigned __int64)&loc_140037AC1 + v12 - 135385), 11),
                          16));
  v14 = (__m128d)0x2F69AuLL;
  v14.m128d_f64[0] = 0.0;
  v15 = ((unsigned __int64)&loc_140046488 - 194200) | (unsigned int)_mm_movemask_pd(v14);
  v16 = _mm_shufflehi_epi16((__m128i)v11, 64);
  v17 = _mm_sub_epi64(_mm_cmpeq_epi16((__m128i)v11, v16), v16).m128i_u64[0] & v15;
  v18 = (__m128)_mm_shufflelo_epi16((__m128i)v15, 32);
  v19 = v17 ^ (unsigned int)_mm_movemask_epi8(_mm_unpackhi_epi8((__m128i)v15, (__m128i)v18));
  v20 = v19 | v13;
  v21 = (__m128i)v19;
  v21.m128i_i64[0] = _mm_andnot_ps(v18, (__m128)v19).m128_i64[1];
  if ( v22 | (2LL * (unsigned int)_mm_movemask_epi8(v21) == 0) )
    v19 = v20;
  __asm { jmp     rcx }
}


// === sub_140019638 @ 0x140019638 (size=0x55e) ===
__int64 __fastcall sub_140019638(__int64 a1, __int64 a2)
{
  unsigned __int8 *v3; // rdx
  __int64 i; // r9
  __int64 v5; // rax
  unsigned __int64 v6; // rcx
  unsigned __int64 *v7; // r9
  __int64 j; // r10
  unsigned __int64 v9; // rcx
  unsigned __int64 v10; // rdx
  __int64 v11; // rdi
  __int64 v12; // rsi
  __int64 v13; // r12
  __int64 v14; // r14
  __int64 v15; // r15
  __int64 v16; // r9
  __int64 v17; // r10
  __int64 v18; // r11
  __int64 v19; // rbx
  __int64 v20; // r8
  __int64 v21; // rdi
  __int64 v22; // r9
  __int64 v23; // r8
  __int64 v24; // rsi
  __int64 v25; // r10
  __int64 v26; // r8
  __int64 v27; // r14
  __int64 v28; // r11
  __int64 v29; // r8
  __int64 v30; // r15
  __int64 v31; // rbx
  __int64 v32; // r8
  __int64 v33; // r8
  __int64 v34; // r8
  __int64 v35; // rdx
  __int64 v36; // rdx
  _QWORD *v37; // r12
  __int64 v38; // rdx
  _QWORD *v41; // [rsp+30h] [rbp-D8h]
  __int64 v42; // [rsp+38h] [rbp-D0h] BYREF
  __int64 v43; // [rsp+40h] [rbp-C8h]
  __int64 v44; // [rsp+48h] [rbp-C0h]
  __int64 v45; // [rsp+50h] [rbp-B8h]
  __int64 v46; // [rsp+58h] [rbp-B0h]
  __int64 v47; // [rsp+60h] [rbp-A8h]
  __int64 v48; // [rsp+68h] [rbp-A0h]
  __int64 v49; // [rsp+70h] [rbp-98h]
  _QWORD v50[14]; // [rsp+78h] [rbp-90h] BYREF
  char v51; // [rsp+E8h] [rbp-20h] BYREF

  v41 = (_QWORD *)(a1 + 8);
  sub_140025780(&v42, a1 + 8, 64);
  v3 = (unsigned __int8 *)(a2 + 2);
  for ( i = 16; i != 0; --i )
  {
    v5 = *v3;
    v6 = (*(v3 - 1) | ((unsigned __int64)*(v3 - 2) << 8)) << 8;
    v3 += 8;
    *(_QWORD *)&v3[(_QWORD)v50 - a2 - 10] = *(v3 - 3)
                                          | ((*(v3 - 4)
                                            | ((*(v3 - 5) | ((*(v3 - 6) | ((*(v3 - 7) | ((v5 | v6) << 8)) << 8)) << 8)) << 8)) << 8);
  }
  v7 = (unsigned __int64 *)&v51;
  for ( j = 64; j != 0; --j )
  {
    v9 = *(v7 - 13);
    v10 = *v7++;
    v7[1] = *(v7 - 6)
          + *(v7 - 15)
          + ((v10 >> 6) ^ __ROL8__(v10, 3) ^ __ROR8__(v10, 19))
          + ((v9 >> 7) ^ __ROR8__(v9, 1) ^ __ROR8__(v9, 8));
  }
  v11 = v49;
  v12 = v48;
  v13 = 0;
  v14 = v47;
  v15 = v46;
  v16 = v45;
  v17 = v44;
  v18 = v43;
  v19 = v42;
  do
  {
    v20 = v11
        + v50[v13]
        + *(_QWORD *)((char *)&unk_140027200 + v13 * 8)
        + (v12 ^ v15 & (v12 ^ v14))
        + (__ROR8__(v15, 14) ^ __ROR8__(v15, 18) ^ __ROL8__(v15, 23));
    v21 = v16 + v20;
    v22 = v20 + (__ROL8__(v19, 25) ^ __ROR8__(v19, 28) ^ __ROL8__(v19, 30)) + (v19 & v18 | v17 & (v19 | v18));
    v23 = v12
        + v50[v13 + 1]
        + *(_QWORD *)((char *)&unk_140027200 + v13 * 8 + 8)
        + (v14 ^ v21 & (v15 ^ v14))
        + (__ROR8__(v21, 14) ^ __ROR8__(v21, 18) ^ __ROL8__(v21, 23));
    v24 = v17 + v23;
    v25 = v23 + (__ROL8__(v22, 30) ^ __ROL8__(v22, 25) ^ __ROR8__(v22, 28)) + (v19 & v22 | v18 & (v19 | v22));
    v26 = v14
        + *(_QWORD *)((char *)&unk_140027200 + v13 * 8 + 16)
        + v50[v13 + 2]
        + (v15 ^ v24 & (v15 ^ v21))
        + (__ROR8__(v24, 14) ^ __ROR8__(v24, 18) ^ __ROL8__(v24, 23));
    v27 = v18 + v26;
    v28 = v26 + (__ROL8__(v25, 30) ^ __ROL8__(v25, 25) ^ __ROR8__(v25, 28)) + (v25 & v22 | v19 & (v25 | v22));
    v29 = v15
        + *(_QWORD *)((char *)&unk_140027200 + v13 * 8 + 24)
        + v50[v13 + 3]
        + (v21 ^ v27 & (v24 ^ v21))
        + (__ROR8__(v27, 14) ^ __ROR8__(v27, 18) ^ __ROL8__(v27, 23));
    v30 = v19 + v29;
    v31 = v29 + (__ROL8__(v28, 25) ^ __ROR8__(v28, 28) ^ __ROL8__(v28, 30)) + (v28 & v25 | v22 & (v28 | v25));
    v32 = v21
        + *(_QWORD *)((char *)&unk_140027200 + v13 * 8 + 32)
        + v50[v13 + 4]
        + (v24 ^ v30 & (v27 ^ v24))
        + (__ROR8__(v30, 14) ^ __ROR8__(v30, 18) ^ __ROL8__(v30, 23));
    v11 = v22 + v32;
    v16 = v32 + (__ROL8__(v31, 25) ^ __ROR8__(v31, 28) ^ __ROL8__(v31, 30)) + (v28 & v31 | v25 & (v28 | v31));
    v33 = v24
        + v50[v13 + 5]
        + *(_QWORD *)((char *)&unk_140027200 + v13 * 8 + 40)
        + (v27 ^ v11 & (v30 ^ v27))
        + (__ROR8__(v11, 14) ^ __ROR8__(v11, 18) ^ __ROL8__(v11, 23));
    v12 = v25 + v33;
    v17 = v33 + (__ROL8__(v16, 25) ^ __ROR8__(v16, 28) ^ __ROL8__(v16, 30)) + (v31 & v16 | v28 & (v31 | v16));
    v34 = v27
        + v50[v13 + 6]
        + *(_QWORD *)((char *)&unk_140027200 + v13 * 8 + 48)
        + (v30 ^ v12 & (v11 ^ v30))
        + (__ROR8__(v12, 14) ^ __ROR8__(v12, 18) ^ __ROL8__(v12, 23));
    v14 = v28 + v34;
    v18 = v34 + (__ROL8__(v17, 25) ^ __ROR8__(v17, 28) ^ __ROL8__(v17, 30)) + (v17 & v16 | v31 & (v17 | v16));
    v35 = v50[v13 + 7]
        + *(_QWORD *)((char *)&unk_140027200 + v13 * 8 + 56)
        + (v11 ^ v14 & (v11 ^ v12))
        + (__ROR8__(v14, 14) ^ __ROR8__(v14, 18) ^ __ROL8__(v14, 23));
    v13 += 8;
    v36 = v30 + v35;
    v15 = v31 + v36;
    v19 = v36 + (__ROL8__(v18, 25) ^ __ROR8__(v18, 28) ^ __ROL8__(v18, 30)) + (v18 & v17 | v16 & (v18 | v17));
  }
  while ( v13 < 80 );
  v37 = v41;
  v38 = 8;
  v42 = v19;
  v45 = v16;
  v44 = v17;
  v43 = v18;
  v49 = v11;
  v48 = v12;
  v47 = v14;
  v46 = v15;
  do
  {
    *v37 += *(_QWORD *)((char *)v37 + (_QWORD)&v42 - a1 - 8);
    ++v37;
    --v38;
  }
  while ( v38 != 0 );
  return 0;
}


