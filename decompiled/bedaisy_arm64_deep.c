// Hex-Rays 9.5 Deep Decompilation of BEDaisy_arm64.sys (0x14044c000..0x140458000)

// === sub_14044D120 @ 0x14044d120 (size=0x140) ===
void __fastcall sub_14044D120(__int64 a1, __int128 *_X1, unsigned __int64 a3, __int64 a4)
{
  unsigned __int64 v5; // x2
  unsigned __int64 v6; // x2
  __int128 v11; // q0
  __int128 v12; // q1
  __int128 v13; // q2
  __int128 v14; // q3
  __int128 v15; // q4
  __int128 v16; // q5
  __int128 *v17; // x10
  __int128 v18; // q6
  __int128 v19; // q7
  _OWORD *v21; // x10
  __int128 v22; // q0
  __int128 v23; // q1
  __int128 v24; // q2
  __int128 v25; // q3
  __int128 v26; // q0
  __int128 v27; // q1
  unsigned __int64 v28; // x2
  __int128 v29; // q0
  unsigned __int64 v30; // x2
  __int64 v31; // d0
  unsigned __int64 v32; // x2
  char v33; // b0
  char v34; // b1
  char v35; // b2
  char v36; // b3
  unsigned __int64 v37; // x2
  char v38; // b0
  char v39; // b1

  _CF = a3 >= 0x20;
  v5 = a3 - 32;
  if ( !_CF )
    goto LABEL_15;
  _CF = v5 >= 0x20;
  v6 = v5 - 32;
  if ( _CF )
  {
    __asm { PRFM            #5, [X1,#0x80] }
    _CF = v6 >= 0x40;
    v6 -= 64LL;
    if ( _CF )
    {
      do
      {
        v11 = *_X1;
        v12 = _X1[1];
        v13 = _X1[2];
        v14 = _X1[3];
        v15 = _X1[4];
        v16 = _X1[5];
        v17 = _X1 + 7;
        v18 = _X1[6];
        _X1 += 8;
        v19 = *v17;
        __asm { PRFM            #5, [X1,#0x80] }
        *(_OWORD *)a4 = v11;
        *(_OWORD *)(a4 + 16) = v12;
        *(_OWORD *)(a4 + 32) = v13;
        *(_OWORD *)(a4 + 48) = v14;
        *(_OWORD *)(a4 + 64) = v15;
        *(_OWORD *)(a4 + 80) = v16;
        v21 = (_OWORD *)(a4 + 112);
        *(_OWORD *)(a4 + 96) = v18;
        a4 += 128;
        *v21 = v19;
        _CF = v6 >= 0x80;
        v6 -= 128LL;
      }
      while ( _CF );
      _CF = __CFADD__(v6, 64);
      v6 += 64LL;
      if ( !_CF )
        goto LABEL_12;
      v6 -= 64LL;
    }
    v22 = *_X1;
    v23 = _X1[1];
    v24 = _X1[2];
    v25 = _X1[3];
    _X1 += 4;
    *(_OWORD *)a4 = v22;
    *(_OWORD *)(a4 + 16) = v23;
    *(_OWORD *)(a4 + 32) = v24;
    *(_OWORD *)(a4 + 48) = v25;
    a4 += 64;
  }
LABEL_12:
  _CF = __CFADD__(v6, 32);
  v5 = v6 + 32;
  if ( _CF )
  {
    v26 = *_X1;
    v27 = _X1[1];
    _X1 += 2;
    v5 -= 32LL;
    *(_OWORD *)a4 = v26;
    *(_OWORD *)(a4 + 16) = v27;
    a4 += 32;
  }
LABEL_15:
  _CF = __CFADD__(v5, 16);
  v28 = v5 + 16;
  if ( _CF )
  {
    v29 = *_X1++;
    v28 -= 16LL;
    *(_OWORD *)a4 = v29;
    a4 += 16;
  }
  _CF = __CFADD__(v28, 8);
  v30 = v28 + 8;
  if ( _CF )
  {
    v31 = *(_QWORD *)_X1;
    _X1 = (__int128 *)((char *)_X1 + 8);
    v30 -= 8LL;
    *(_QWORD *)a4 = v31;
    a4 += 8;
  }
  _CF = __CFADD__(v30, 4);
  v32 = v30 + 4;
  if ( _CF )
  {
    v33 = *(_BYTE *)_X1;
    v34 = *((_BYTE *)_X1 + 1);
    v35 = *((_BYTE *)_X1 + 2);
    v36 = *((_BYTE *)_X1 + 3);
    _X1 = (__int128 *)((char *)_X1 + 4);
    v32 -= 4LL;
    *(_BYTE *)a4 = v33;
    *(_BYTE *)(a4 + 1) = v34;
    *(_BYTE *)(a4 + 2) = v35;
    *(_BYTE *)(a4 + 3) = v36;
    a4 += 4;
  }
  _CF = __CFADD__(v32, 2);
  v37 = v32 + 2;
  if ( _CF )
  {
    v38 = *(_BYTE *)_X1;
    v39 = *((_BYTE *)_X1 + 1);
    _X1 = (__int128 *)((char *)_X1 + 2);
    v37 -= 2LL;
    *(_BYTE *)a4 = v38;
    *(_BYTE *)(a4 + 1) = v39;
    a4 += 2;
  }
  if ( v37 != -2 )
    *(_BYTE *)a4 = *(_BYTE *)_X1;
}


// === sub_14044D2A0 @ 0x14044d2a0 (size=0x168) ===
void __fastcall sub_14044D2A0(__int64 a1, __int64 a2, unsigned __int64 a3, __int64 a4)
{
  bool v4; // cf
  unsigned __int64 v5; // x2
  unsigned __int64 v6; // x2
  __int128 v7; // q1
  __int128 v8; // q2
  __int128 v9; // q3
  __int128 v10; // q4
  __int128 v11; // q5
  __int128 v12; // q6
  __int128 v13; // q7
  __int128 v14; // q1
  __int128 v15; // q2
  __int128 v16; // q3
  __int128 v17; // q1
  unsigned __int64 v18; // x2
  unsigned __int64 v19; // x2
  unsigned __int64 v20; // x2
  char v21; // b1
  char v22; // b2
  char v23; // b3
  unsigned __int64 v24; // x2
  char v25; // b1

  v4 = a3 >= 0x20;
  v5 = a3 - 32;
  if ( !v4 )
    goto LABEL_15;
  v4 = v5 >= 0x20;
  v6 = v5 - 32;
  if ( v4 )
  {
    v4 = v6 >= 0x40;
    v6 -= 64LL;
    if ( v4 )
    {
      do
      {
        a2 -= 128;
        v7 = *(_OWORD *)(a2 + 16);
        v8 = *(_OWORD *)(a2 + 32);
        v9 = *(_OWORD *)(a2 + 48);
        v10 = *(_OWORD *)(a2 + 64);
        v11 = *(_OWORD *)(a2 + 80);
        v12 = *(_OWORD *)(a2 + 96);
        a4 -= 128;
        v13 = *(_OWORD *)(a2 + 112);
        *(_OWORD *)a4 = *(_OWORD *)a2;
        *(_OWORD *)(a4 + 16) = v7;
        *(_OWORD *)(a4 + 32) = v8;
        *(_OWORD *)(a4 + 48) = v9;
        *(_OWORD *)(a4 + 64) = v10;
        *(_OWORD *)(a4 + 80) = v11;
        *(_OWORD *)(a4 + 96) = v12;
        *(_OWORD *)(a4 + 112) = v13;
        v4 = v6 >= 0x80;
        v6 -= 128LL;
      }
      while ( v4 );
      v4 = __CFADD__(v6, 64);
      v6 += 64LL;
      if ( !v4 )
        goto LABEL_12;
      v6 -= 64LL;
    }
    a2 -= 64;
    a4 -= 64;
    v14 = *(_OWORD *)(a2 + 16);
    v15 = *(_OWORD *)(a2 + 32);
    v16 = *(_OWORD *)(a2 + 48);
    *(_OWORD *)a4 = *(_OWORD *)a2;
    *(_OWORD *)(a4 + 16) = v14;
    *(_OWORD *)(a4 + 32) = v15;
    *(_OWORD *)(a4 + 48) = v16;
  }
LABEL_12:
  v4 = __CFADD__(v6, 32);
  v5 = v6 + 32;
  if ( v4 )
  {
    a2 -= 32;
    a4 -= 32;
    v17 = *(_OWORD *)(a2 + 16);
    v5 -= 32LL;
    *(_OWORD *)a4 = *(_OWORD *)a2;
    *(_OWORD *)(a4 + 16) = v17;
  }
LABEL_15:
  v4 = __CFADD__(v5, 16);
  v18 = v5 + 16;
  if ( v4 )
  {
    a2 -= 16;
    a4 -= 16;
    v18 -= 16LL;
    *(_OWORD *)a4 = *(_OWORD *)a2;
  }
  v4 = __CFADD__(v18, 8);
  v19 = v18 + 8;
  if ( v4 )
  {
    a2 -= 8;
    a4 -= 8;
    v19 -= 8LL;
    *(_QWORD *)a4 = *(_QWORD *)a2;
  }
  v4 = __CFADD__(v19, 4);
  v20 = v19 + 4;
  if ( v4 )
  {
    a2 -= 4;
    a4 -= 4;
    v21 = *(_BYTE *)(a2 + 1);
    v22 = *(_BYTE *)(a2 + 2);
    v23 = *(_BYTE *)(a2 + 3);
    v20 -= 4LL;
    *(_BYTE *)a4 = *(_BYTE *)a2;
    *(_BYTE *)(a4 + 1) = v21;
    *(_BYTE *)(a4 + 2) = v22;
    *(_BYTE *)(a4 + 3) = v23;
  }
  v4 = __CFADD__(v20, 2);
  v24 = v20 + 2;
  if ( v4 )
  {
    a2 -= 2;
    a4 -= 2;
    v25 = *(_BYTE *)(a2 + 1);
    v24 -= 2LL;
    *(_BYTE *)a4 = *(_BYTE *)a2;
    *(_BYTE *)(a4 + 1) = v25;
  }
  if ( v24 != -2 )
    *(_BYTE *)(a4 - 1) = *(_BYTE *)(a2 - 1);
}


// === sub_14044D420 @ 0x14044d420 (size=0x1ac) ===
int8x16_t *__fastcall sub_14044D420(int8x16_t *result, unsigned int a2, __int64 a3)
{
  int8x16_t *v3; // x10
  int8x16_t v4; // q16
  unsigned __int8 *v5; // x10
  unsigned __int8 *v6; // x10
  __int64 v7; // x9
  bool v8; // cc
  __int64 v9; // x9
  __int64 v10; // x8
  __int64 v11; // x9

  v3 = result;
  v4 = vdupq_n_s8(a2);
  if ( a3 > 32 )
  {
    if ( a3 >= 1536 )
    {
      if ( ((unsigned __int8)result & 0xF) != 0 )
      {
        v10 = 16LL - ((unsigned __int8)result & 0xF);
        a3 -= v10;
        *result = v4;
        v3 = (int8x16_t *)((char *)result + v10);
      }
      if ( a3 >= 0x80000 )
      {
        v9 = a3 >> 5;
        do
        {
          v8 = v9-- <= 1;
          *v3 = v4;
          v3[1] = v4;
          v3 += 2;
        }
        while ( !v8 );
        a3 &= 0x1Fu;
        if ( a3 == 0 )
          return result;
      }
      else
      {
        v11 = a3 >> 6;
        do
        {
          v8 = v11-- <= 1;
          *v3 = v4;
          v3[1] = v4;
          v3[2] = v4;
          v3[3] = v4;
          v3 += 4;
        }
        while ( !v8 );
        a3 &= 0x3Fu;
        if ( a3 == 0 )
          return result;
        if ( a3 >= 32 )
        {
          *v3 = v4;
          v3[1] = v4;
          v3 += 2;
          a3 -= 32;
          if ( a3 == 0 )
            return result;
        }
      }
    }
    else
    {
      v7 = a3 >> 5;
      do
      {
        v8 = v7-- <= 1;
        *v3 = v4;
        v3[1] = v4;
        v3 += 2;
      }
      while ( !v8 );
      a3 &= 0x1Fu;
      if ( a3 == 0 )
        return result;
    }
  }
  switch ( a3 )
  {
    case 0LL:
      return result;
    case 1LL:
      goto LABEL_11;
    case 2LL:
      goto LABEL_8;
    case 3LL:
      goto LABEL_15;
    case 4LL:
      goto LABEL_13;
    case 5LL:
      goto LABEL_10;
    case 6LL:
      goto LABEL_7;
    case 7LL:
      goto LABEL_5;
    case 8LL:
      v3->n128_u64[0] = v4.n128_u64[0];
      return result;
    case 9LL:
      v3->n128_u64[0] = v4.n128_u64[0];
      v3->n128_u8[8] = v4.n128_u8[0];
      return result;
    case 10LL:
      v3->n128_u64[0] = v4.n128_u64[0];
      v6 = &v3->n128_u8[8];
      *v6 = v4.n128_u8[0];
      v6[1] = v4.n128_u8[0];
      return result;
    case 11LL:
      v3->n128_u64[0] = v4.n128_u64[0];
      v3 = (int8x16_t *)((char *)v3 + 8);
LABEL_15:
      v3->n128_u8[0] = v4.n128_u8[0];
      v3->n128_u8[1] = v4.n128_u8[0];
      v3->n128_u8[2] = v4.n128_u8[0];
      return result;
    case 12LL:
      v3->n128_u64[0] = v4.n128_u64[0];
      v3 = (int8x16_t *)((char *)v3 + 8);
LABEL_13:
      v3->n128_u8[0] = v4.n128_u8[0];
      v3->n128_u8[1] = v4.n128_u8[0];
      v3->n128_u8[2] = v4.n128_u8[0];
      v3->n128_u8[3] = v4.n128_u8[0];
      return result;
    case 13LL:
      v3->n128_u64[0] = v4.n128_u64[0];
      v3 = (int8x16_t *)((char *)v3 + 8);
LABEL_10:
      v3->n128_u8[0] = v4.n128_u8[0];
      v3->n128_u8[1] = v4.n128_u8[0];
      v3->n128_u8[2] = v4.n128_u8[0];
      v3->n128_u8[3] = v4.n128_u8[0];
      v3 = (int8x16_t *)((char *)v3 + 4);
LABEL_11:
      v3->n128_u8[0] = v4.n128_u8[0];
      return result;
    case 14LL:
      v3->n128_u64[0] = v4.n128_u64[0];
      v3 = (int8x16_t *)((char *)v3 + 8);
LABEL_7:
      v3->n128_u8[0] = v4.n128_u8[0];
      v3->n128_u8[1] = v4.n128_u8[0];
      v3->n128_u8[2] = v4.n128_u8[0];
      v3->n128_u8[3] = v4.n128_u8[0];
      v3 = (int8x16_t *)((char *)v3 + 4);
LABEL_8:
      v3->n128_u8[0] = v4.n128_u8[0];
      v3->n128_u8[1] = v4.n128_u8[0];
      return result;
    case 15LL:
      v3->n128_u64[0] = v4.n128_u64[0];
      v3 = (int8x16_t *)((char *)v3 + 8);
LABEL_5:
      v3->n128_u8[0] = v4.n128_u8[0];
      v3->n128_u8[1] = v4.n128_u8[0];
      v3->n128_u8[2] = v4.n128_u8[0];
      v3->n128_u8[3] = v4.n128_u8[0];
      v5 = &v3->n128_u8[4];
      *v5 = v4.n128_u8[0];
      v5[1] = v4.n128_u8[0];
      v5[2] = v4.n128_u8[0];
      return result;
    case 16LL:
      goto LABEL_20;
    case 17LL:
    case 18LL:
    case 19LL:
    case 20LL:
    case 21LL:
    case 22LL:
    case 23LL:
    case 24LL:
    case 25LL:
    case 26LL:
    case 27LL:
    case 28LL:
    case 29LL:
    case 30LL:
    case 31LL:
    case 32LL:
      *(int8x16_t *)((char *)v3 + a3 - 16) = v4;
LABEL_20:
      *v3 = v4;
      break;
    default:
      abort();
  }
  return result;
}


// === sub_14044D5D0 @ 0x14044d5d0 (size=0xa0) ===
__int64 __fastcall sub_14044D5D0(__int64 a1)
{
  return sub_140342FD8(a1);
}


// === BE_ObPreOperationCallback @ 0x14044d670 (size=0x9d4) ===
__int64 BE_ObPreOperationCallback()
{
  __int64 v0; // x0
  __int64 v1; // x1
  __int64 v2; // x2
  __int64 v3; // x3
  __int64 v4; // x4
  __int64 v5; // x5
  __int64 v6; // x24
  int *v7; // x23
  __int64 v8; // x10
  int v9; // w20
  __int64 v10; // x25
  __int64 v11; // x0
  __int64 v12; // x0
  __int64 v13; // x1
  __int64 v14; // x2
  __int64 v15; // x3
  __int64 v16; // x4
  __int64 v17; // x5
  __int64 v18; // x6
  __int64 v19; // x7
  _DWORD *v20; // x26
  __int64 v21; // x25
  __int64 v22; // x0
  __int64 v23; // x0
  __int64 v24; // x0
  __int64 v25; // x0
  __int64 v26; // x0
  __int64 v27; // x0
  __int64 v28; // x0
  __int64 v29; // x0
  __int64 v30; // x1
  __int64 v31; // x2
  __int64 v32; // x3
  __int64 v33; // x4
  __int64 v34; // x5
  __int64 v35; // x0
  __int64 v36; // x0
  __int64 v37; // x0
  __int64 v38; // x1
  __int64 v39; // x2
  __int64 v40; // x3
  __int64 v41; // x4
  __int64 v42; // x5
  __int64 v43; // x0
  __int64 v44; // x0
  __int64 v45; // x23
  __int64 v46; // x25
  __int64 v47; // x20
  __int64 v48; // x20
  __int64 v49; // x25
  __int64 v50; // x23
  int v51; // w8
  __int64 v52; // x0
  __int64 v53; // x0
  int v54; // w9
  __int64 *v55; // x8
  __int64 v56; // x26
  __int64 v57; // x20
  __int64 v58; // x0
  __int64 v59; // x25
  __int64 v60; // x0
  __int64 v61; // x0
  __int64 v62; // x0
  __int64 v63; // x1
  __int64 v64; // x2
  __int64 v65; // x3
  __int64 v66; // x4
  __int64 v67; // x5
  __int64 v68; // x0
  _QWORD v70[2]; // [xsp+0h] [xbp-70h] BYREF
  _QWORD v71[2]; // [xsp+10h] [xbp-60h] BYREF
  char v72[16]; // [xsp+20h] [xbp-50h] BYREF
  char v73[16]; // [xsp+30h] [xbp-40h] BYREF
  char v74[16]; // [xsp+40h] [xbp-30h] BYREF
  char v75[16]; // [xsp+50h] [xbp-20h] BYREF
  char v76[16]; // [xsp+60h] [xbp-10h] BYREF

  v0 = sub_14044D060();
  v6 = v1;
  if ( *(_DWORD *)v1 != 1 && *(_DWORD *)v1 != 2 )
  {
    DbgRaiseAssertionFailure();
    JUMPOUT(0x14044D6B4LL);
  }
  v7 = *(int **)(v1 + 32);
  v8 = *(_QWORD *)(v1 + 16);
  v9 = 0;
  if ( v8 != *(_QWORD *)off_1404633A0 )
  {
    if ( v8 != *(_QWORD *)off_140463320 )
      return sub_14044D078(0);
    v56 = off_140463718(*(_QWORD *)(v1 + 8));
    if ( g_ProtectedProcessId == v56 || *(_QWORD *)(v6 + 8) == qword_1404631D8 )
    {
LABEL_83:
      v12 = ((__int64 (*)(void))off_140463370)();
      if ( v56 == v12 )
        return sub_14044D078(0);
      v20 = (_DWORD *)(v6 + 4);
      if ( (*(_DWORD *)(v6 + 4) & 1) != 0 )
        goto LABEL_91;
      if ( v9 != 0
        || (v12 = ((__int64 (*)(void))off_140463370)()) != qword_140463660
        || (v12 = off_1404631C0(v12)) != qword_140463668 )
      {
        *v7 &= 0xFFFFFFE7;
      }
      if ( *(_QWORD *)(v6 + 8) != qword_1404631D8 )
        goto LABEL_91;
      goto LABEL_90;
    }
    v57 = off_1404634D0(*(_QWORD *)(v6 + 8));
    v58 = (*(__int64 (__fastcall **)(__int64))((char *)&qword_14046308C + 4))(v57);
    v59 = v58;
    if ( g_ProtectedProcess != 0 )
    {
      if ( v58 == g_ProtectedProcessId )
      {
        if ( dword_140459014 == -1 || (v60 = off_140463360(v57), (unsigned int)off_140463258(v60, byte_140463680) == 0) )
        {
LABEL_82:
          v9 = 1;
          goto LABEL_83;
        }
      }
      if ( g_ProtectedProcess != 0 )
        return sub_14044D078(0);
    }
    if ( qword_140463278 == 0 || v59 != qword_140463278 )
      return sub_14044D078(0);
    goto LABEL_82;
  }
  if ( g_ProtectedProcess != *(_QWORD *)(v1 + 8) )
  {
    v0 = (*(__int64 (__fastcall **)(_QWORD))((char *)&qword_14046308C + 4))(*(_QWORD *)(v1 + 8));
    v10 = v0;
    if ( g_ProtectedProcess == 0 )
      goto LABEL_11;
    if ( v0 != g_ProtectedProcessId
      || dword_140459014 != -1
      && (v11 = off_140463360(*(_QWORD *)(v6 + 8)), (_DWORD)(v0 = off_140463258(v11, byte_140463680)) != 0) )
    {
      if ( g_ProtectedProcess != 0 )
        return sub_14044D078(0);
LABEL_11:
      if ( qword_140463278 == 0 || v10 != qword_140463278 )
        return sub_14044D078(0);
    }
    v9 = 1;
  }
  byte_14046304D = 1;
  v12 = off_140463408(v0, v1, v2, v3, v4, v5);
  if ( *(_QWORD *)(v6 + 8) == v12 )
    return sub_14044D078(0);
  v20 = (_DWORD *)(v6 + 4);
  if ( (*(_DWORD *)(v6 + 4) & 1) != 0 )
    goto LABEL_91;
  v12 = ((__int64 (*)(void))off_140463370)();
  v21 = v12;
  if ( v9 != 0 )
    goto LABEL_71;
  if ( dword_140459014 != -1 && dword_140459014 < 3 && *(_DWORD *)v6 == 1 && v12 == qword_140463660 )
  {
    v12 = off_1404631C0(v12);
    if ( v12 == qword_140463668 )
    {
      ++dword_140459014;
      goto LABEL_91;
    }
  }
  if ( qword_140463418 == 0 || qword_140463040 == 0 && v21 != qword_140463418 )
  {
    strcpy(v75, "csrss.exe");
    v22 = off_140463408(v12, v13, v14, v15, v16, v17);
    v23 = off_140463360(v22);
    v12 = off_140463258(v23, v75);
    if ( (_DWORD)v12 == 0 )
    {
      if ( qword_140463418 != 0 )
        v55 = &qword_140463040;
      else
        v55 = &qword_140463418;
      *v55 = v21;
      goto LABEL_90;
    }
  }
  if ( byte_14046304F == 0
    || qword_1404634E0 != 0
    || (*v7 & 0x38) == 0
    || (strcpy(v76, "lsass.exe"),
        v24 = off_140463408(v12, v13, v14, v15, v16, v17),
        v25 = off_140463360(v24),
        (_DWORD)(v12 = off_140463258(v25, v76)) != 0) )
  {
    v26 = off_140463408(v12, v13, v14, v15, v16, v17);
    v12 = (*(__int64 (__fastcall **)(__int64))((char *)&qword_14046308C + 4))(v26);
    if ( v12 == g_ProtectedProcessId && (*v7 & 0x38) != 0 )
    {
      strcpy((char *)v70, "UnityCrashHand");
      strcpy((char *)v71, "CrashReportCli");
      strcpy(v72, "crashpad_handl");
      v27 = off_140463408(v12, v13, v14, v15, v16, v17);
      v28 = off_140463360(v27);
      v29 = off_140463258(v28, v70);
      if ( (_DWORD)v29 == 0
        || (v35 = off_140463408(v29, v30, v31, v32, v33, v34),
            v36 = off_140463360(v35),
            (_DWORD)(v37 = off_140463258(v36, v71)) == 0)
        || (v43 = off_140463408(v37, v38, v39, v40, v41, v42),
            v44 = off_140463360(v43),
            (_DWORD)(v12 = off_140463258(v44, v72)) == 0) )
      {
        off_140463060(&unk_140463440, 0, 0, 0, 0);
        v45 = qword_1404635C0;
        g_ProtectedProcess = 0;
        g_ProtectedProcessId = 0;
        v46 = 0;
        qword_140463278 = 0;
        while ( v45 != 0 )
        {
          if ( *(_DWORD *)(v45 + 1048) == 1 )
          {
            v46 = v45;
            v45 = *(_QWORD *)(v45 + 1064);
          }
          else
          {
            if ( *(_DWORD *)(qword_1404635C0 + 1048) == 0 )
              off_140463290(*(_QWORD *)(qword_1404635C0 + 1056), 0, 0);
            off_140463348(*(_QWORD *)(qword_1404635C0 + 1056), 0);
            v47 = *(_QWORD *)(v45 + 1064);
            if ( v46 != 0 )
            {
              *(_QWORD *)(v46 + 1064) = v47;
              v47 = *(_QWORD *)(v45 + 1064);
            }
            else
            {
              qword_1404635C0 = *(_QWORD *)(v45 + 1064);
            }
            off_140463348(v45, 0);
            v45 = v47;
          }
        }
        v48 = g_ModuleListHead;
        v49 = 0;
        if ( g_ModuleListHead != 0 )
        {
          do
          {
            v50 = *(_QWORD *)(v48 + 544);
            if ( *(_DWORD *)(v48 + 536) != 0 )
            {
              v49 = v48;
            }
            else
            {
              if ( v49 != 0 )
              {
                *(_QWORD *)(v49 + 544) = v50;
                v50 = *(_QWORD *)(v48 + 544);
              }
              else
              {
                g_ModuleListHead = *(_QWORD *)(v48 + 544);
              }
              if ( v48 == qword_140463270 )
                qword_140463270 = v49;
              off_140463348(v48, 0);
            }
            v48 = v50;
          }
          while ( v50 != 0 );
        }
        v12 = off_140463760(&unk_140463440, 0);
        goto LABEL_91;
      }
    }
    if ( *(_DWORD *)v6 != 1 && (v21 == qword_140463418 || v21 == qword_140463040) )
      goto LABEL_90;
    strcpy(v73, "BlackCipher64.");
    v51 = *v7;
    strcpy(v74, "VeiledExperts-");
    if ( (v51 & 0x43A) != 0 && qword_1404636C0 == 0 )
    {
      v52 = off_140463408(v12, v13, v14, v15, v16, v17);
      v53 = off_140463360(v52);
      v12 = off_140463258(v53, v73);
      if ( (_DWORD)v12 == 0 )
      {
        v12 = off_140463258(byte_140463680, v74);
        if ( (_DWORD)v12 == 0 )
        {
          qword_1404636C0 = v21;
          v54 = -43;
LABEL_66:
          *v7 &= v54;
          goto LABEL_91;
        }
      }
    }
LABEL_71:
    v54 = -1083;
    goto LABEL_66;
  }
  qword_1404634E0 = v21;
LABEL_90:
  *v7 &= ~2u;
LABEL_91:
  if ( (*v20 & 1) == 0 )
  {
    v61 = off_140463370(v12, v13, v14, v15, v16, v17, v18, v19, v70[0], v70[1], v71[0], v71[1]);
    v62 = off_1404631C0(v61);
    v68 = off_140463408(v62, v63, v64, v65, v66, v67);
    off_140463360(v68);
    if ( *(_QWORD *)(v6 + 16) == *(_QWORD *)off_1404633A0 )
      ((void (__fastcall *)(_QWORD))off_140463478)(*(_QWORD *)(v6 + 8));
    else
      off_140463718(*(_QWORD *)(v6 + 8));
  }
  return sub_14044D078(0);
}


// === sub_14044E080 @ 0x14044e080 (size=0x160) ===
__int64 __fastcall sub_14044E080(__int64 a1)
{
  return sub_140344FDC(a1);
}


// === BE_CheckModuleEntryHelper @ 0x14044e1e0 (size=0x50) ===
bool __fastcall BE_CheckModuleEntryHelper(unsigned __int16 **a1)
{
  return **a1 == 23117;
}


// === BE_LoadImageNotifyRoutine @ 0x14044e230 (size=0x42c) ===
__int64 __fastcall BE_LoadImageNotifyRoutine(__int64 result, __int64 a2, __int64 a3)
{
  unsigned __int16 *v3; // x20
  __int64 v5; // x21
  __int64 v6; // x9
  int v7; // t1
  unsigned __int64 v8; // x24
  int8x16_t *v9; // x0
  unsigned __int64 v10; // x2
  __int64 v11; // x9
  unsigned __int64 v12; // x8
  __int64 v13; // x8
  int v14; // w8
  void (__fastcall *v15)(__int64); // x19
  __int64 v16; // x20
  unsigned __int64 v17; // x9
  __int64 v18; // x0
  __int64 v19; // x0
  __int64 v20; // x0
  int8x16_t *v21; // x0
  __int64 v22; // x22
  unsigned __int64 v23; // x2
  __int64 v24; // x9
  unsigned __int64 v25; // x9
  __int64 v26; // x8
  unsigned __int8 (__fastcall *v27)(__int64); // x19
  __int64 v28; // x20
  unsigned __int16 *v29; // [xsp+10h] [xbp+10h] BYREF

  v3 = (unsigned __int16 *)result;
  if ( a2 != 0 )
  {
    if ( a2 == g_ProtectedProcessId && g_ProtectedProcess != 0 )
    {
      off_140463060(&unk_140463440, 0, 0, 0, 0);
      v5 = g_ModuleListHead;
      if ( g_ModuleListHead == 0 )
        goto LABEL_12;
      do
      {
        v6 = v5 + 12;
        if ( *(_WORD *)(v5 + 12) != 0 )
        {
          do
          {
            v7 = *(__int16 *)(v6 + 2);
            v6 += 2;
          }
          while ( v7 != 0 );
        }
        v8 = *v3;
        if ( (v6 - (v5 + 12)) >> 1 == v8 >> 1
          && (unsigned int)((__int64 (__fastcall *)(__int64, _QWORD, unsigned __int64))off_140463500)(
                             v5 + 12,
                             *((_QWORD *)v3 + 1),
                             v8 >> 1) == 0
          && !BE_CheckModuleEntryHelper((unsigned __int16 **)v5) )
        {
          break;
        }
        v5 = *(_QWORD *)(v5 + 544);
      }
      while ( v5 != 0 );
      if ( v5 == 0 )
      {
LABEL_12:
        v9 = (int8x16_t *)((__int64 (__fastcall *)(__int64, __int64, __int64))off_1404634A8)(1, 552, 17730);
        v5 = (__int64)v9;
        if ( v9 == nullptr )
        {
LABEL_30:
          v18 = off_140463760(&unk_140463440, 0);
          v19 = ((__int64 (__fastcall *)(__int64))off_140463370)(v18);
          v20 = off_1404631C0(v19);
          return KeGetCurrentIrql(v20);
        }
        sub_14044D420(v9, 0, 552);
        if ( g_ModuleListHead != 0 )
          *(_QWORD *)(qword_140463270 + 544) = v5;
        else
          g_ModuleListHead = v5;
        v10 = *v3;
        qword_140463270 = v5;
        if ( (unsigned int)v10 <= 0x200 )
        {
          v11 = 0;
        }
        else
        {
          v11 = (v10 >> 1) - 256;
          v10 = 512;
        }
        sub_14044D0E0(v5 + 12, *((_QWORD *)v3 + 1) + 2 * v11, v10);
        v12 = *v3;
        if ( (unsigned int)v12 <= 0x200 )
          v13 = v12 >> 1;
        else
          v13 = 256;
        *(_WORD *)(v5 + 2 * (v13 + 6)) = 0;
      }
      *(_QWORD *)v5 = *(_QWORD *)(a3 + 8);
      v14 = *(_DWORD *)(v5 + 536);
      *(_DWORD *)(v5 + 8) = *(_DWORD *)(a3 + 24);
      if ( v14 == 0 && byte_1404631BC != 0 )
      {
        v15 = (void (__fastcall *)(__int64))off_140463678;
        byte_1404631BC = 0;
        *(_DWORD *)(v5 + 536) = 1;
        v16 = *(_QWORD *)(a3 + 40);
        *(_QWORD *)(v5 + 528) = v16;
        v15(v16);
      }
      if ( byte_14046304E != 0 )
      {
        v17 = *(_QWORD *)(a3 + 8);
        if ( qword_140463528 >= v17 && qword_140463528 < v17 + *(_QWORD *)(a3 + 24) )
        {
          byte_14046304E = 0;
          qword_140463528 = 0;
        }
      }
      goto LABEL_30;
    }
  }
  else
  {
    result = ((__int64 (__fastcall *)(_QWORD, unsigned __int16 **))off_140463570)(*(_QWORD *)(a3 + 40), &v29);
    if ( (result & 0x80000000) == 0 )
    {
      v21 = (int8x16_t *)((__int64 (__fastcall *)(__int64, __int64, __int64))off_1404634A8)(1, 1328, 17730);
      v22 = (__int64)v21;
      if ( v21 != nullptr )
      {
        sub_14044D420(v21, 0, 1328);
        v23 = *v29;
        if ( (unsigned int)v23 <= 0x200 )
        {
          v24 = 0;
        }
        else
        {
          v24 = (v23 >> 1) - 256;
          v23 = 512;
        }
        sub_14044D0E0(v22 + 258, *((_QWORD *)v29 + 1) + 2 * v24, v23);
        v25 = *v29;
        v26 = 256;
        if ( (unsigned int)v25 <= 0x200 )
          v26 = v25 >> 1;
        v27 = (unsigned __int8 (__fastcall *)(__int64))off_1404635F8;
        *(_WORD *)(v22 + 2 * (v26 + 129)) = 0;
        *(_DWORD *)(v22 + 1296) = *(_DWORD *)(a3 + 24);
        v28 = *(_QWORD *)(a3 + 8);
        *(_QWORD *)(v22 + 1288) = v28;
        if ( v27(v28) != 0 )
        {
          *(_DWORD *)(v22 + 1300) = *(_DWORD *)(*(_QWORD *)(a3 + 8) + *(int *)(*(_QWORD *)(a3 + 8) + 60LL) + 40LL);
          *(_DWORD *)(v22 + 1304) = *(_DWORD *)(*(_QWORD *)(a3 + 8) + *(int *)(*(_QWORD *)(a3 + 8) + 60LL) + 8LL);
          *(_DWORD *)(v22 + 1308) = *(_DWORD *)(*(_QWORD *)(a3 + 8) + *(int *)(*(_QWORD *)(a3 + 8) + 60LL) + 172LL);
        }
        off_140463060(&unk_140463440, 0, 0, 0, 0);
        if ( g_DriverLoadQueueHead1 != 0 )
          *((_QWORD *)off_1404631E0 + 165) = v22;
        else
          g_DriverLoadQueueHead1 = v22;
        off_1404631E0 = (_UNKNOWN *)v22;
        if ( g_DriverLoadQueueHead2 != 0 )
          *((_QWORD *)off_140463580 + 165) = v22;
        else
          g_DriverLoadQueueHead2 = v22;
        off_140463580 = (_UNKNOWN *)v22;
        off_140463760(&unk_140463440, 0);
      }
      return off_140463348(v29, 0);
    }
  }
  return result;
}


// === sub_14044E660 @ 0x14044e660 (size=0x1a0) ===
// attributes: thunk
__int64 sub_14044E660()
{
  return sub_140046D80();
}


// === BE_CreateThreadNotifyRoutine @ 0x14044e810 (size=0x218) ===
__int64 BE_CreateThreadNotifyRoutine()
{
  __int64 v0; // x0
  char v1; // w2
  __int64 v2; // x1
  __int64 v3; // x22
  __int64 CurrentThread; // x0
  __int64 v5; // x10
  __int64 v7; // [xsp+0h] [xbp-20h] BYREF
  __int64 v8; // [xsp+8h] [xbp-18h] BYREF
  unsigned __int64 v9; // [xsp+10h] [xbp-10h] BYREF
  _QWORD v10[3]; // [xsp+18h] [xbp-8h] BYREF

  v0 = sub_14044D060();
  v3 = v2;
  if ( v0 == g_ProtectedProcessId && g_ProtectedProcess != 0 && v1 != 0 )
  {
    CurrentThread = KeGetCurrentThread();
    v0 = off_140463718(CurrentThread);
    if ( v0 != g_ProtectedProcessId )
    {
      if ( qword_140463528 != 0 && byte_14046304E != 0 )
        byte_14046304E = 0;
      v0 = off_140463750(v3, &v8);
      if ( (v0 & 0x80000000) == 0 )
      {
        if ( (off_1404633A8(v8, 512, 0, 0, *(_QWORD *)off_140463320, 0, &v7) & 0x80000000) == 0 )
        {
          if ( (off_140463710(v7, 9, &v9, 8, 0) & 0x80000000) == 0 )
          {
            off_140463060(&unk_140463440, 0, 0, 0, 0);
            v5 = g_ModuleListHead;
            if ( g_ModuleListHead == 0 )
              goto LABEL_17;
            do
            {
              if ( *(_QWORD *)v5 <= v9 && *(_QWORD *)v5 + (unsigned __int64)*(unsigned int *)(v5 + 8) > v9 )
                break;
              v5 = *(_QWORD *)(v5 + 544);
            }
            while ( v5 != 0 );
            if ( v5 == 0 )
            {
LABEL_17:
              if ( byte_14046304E != 0 || qword_140463528 == 0 )
                qword_140463528 = v9;
            }
            off_140463760(&unk_140463440, 0);
          }
          off_140463080(v7);
        }
        v0 = off_1404633D8(v8);
      }
      if ( qword_140463528 != 0 && byte_14046304E == 0 )
      {
        *(_QWORD *)((char *)v10 + 1) = qword_140463528;
        LOBYTE(v10[0]) = 3;
        v0 = sub_14044E660(v10, 9);
      }
    }
  }
  return sub_14044D078(v0);
}


// === sub_14044EA28 @ 0x14044ea28 (size=0x118) ===
// attributes: thunk
__int64 sub_14044EA28()
{
  return sub_14020954C();
}


// === sub_14044EB40 @ 0x14044eb40 (size=0x1a0) ===
__int64 __fastcall sub_14044EB40(__int64 a1)
{
  return sub_140346FE0(a1);
}


// === sub_14044ECE0 @ 0x14044ece0 (size=0x630) ===
__int64 sub_14044ECE0()
{
  __int64 v0; // x0
  unsigned int *v1; // x24
  int v2; // w20
  __int64 v3; // x0
  unsigned int v4; // w20
  int j; // w25
  __int64 v6; // x10
  int v7; // w9
  unsigned int *i; // x21
  __int64 v9; // x24
  int v10; // w27
  unsigned int v11; // w23
  __int64 v12; // x26
  unsigned int v13; // w12
  unsigned int k; // w11
  __int64 (__fastcall *v15)(__int64, __int64, _QWORD, _QWORD, _QWORD, _QWORD, __int64 *); // x19
  __int64 v16; // x10
  unsigned __int64 v17; // x11
  unsigned __int64 v18; // x9
  signed int m; // w24
  __int64 v20; // x9
  unsigned int *v21; // x26
  __int64 *v22; // x12
  __int64 v23; // x9
  __int64 v24; // x10
  __int64 v25; // x11
  __int64 v26; // x8
  __int64 v27; // x9
  __int64 v28; // x10
  __int64 v29; // x11
  __int64 v30; // x11
  unsigned int v31; // w9
  __int64 v32; // x10
  __int64 v33; // x8
  int v34; // w8
  unsigned int v36; // [xsp+0h] [xbp-D0h] BYREF
  int v37; // [xsp+4h] [xbp-CCh]
  __int64 v38; // [xsp+8h] [xbp-C8h] BYREF
  __int64 v39; // [xsp+10h] [xbp-C0h] BYREF
  _QWORD *v40; // [xsp+18h] [xbp-B8h]
  __int64 v41; // [xsp+20h] [xbp-B0h]
  __int64 v42; // [xsp+28h] [xbp-A8h]
  __int64 v43; // [xsp+30h] [xbp-A0h] BYREF
  __int64 v44; // [xsp+38h] [xbp-98h] BYREF
  __int64 v45; // [xsp+40h] [xbp-90h]
  __int64 v46; // [xsp+48h] [xbp-88h]
  __int64 v47[4]; // [xsp+50h] [xbp-80h] BYREF
  char v48; // [xsp+70h] [xbp-60h] BYREF
  __int64 v49; // [xsp+71h] [xbp-5Fh]
  __int64 v50; // [xsp+79h] [xbp-57h]
  __int64 v51; // [xsp+81h] [xbp-4Fh]
  __int64 v52; // [xsp+89h] [xbp-47h]
  __int64 v53; // [xsp+91h] [xbp-3Fh]
  __int64 v54; // [xsp+99h] [xbp-37h]
  __int64 v55; // [xsp+A1h] [xbp-2Fh]
  __int64 v56; // [xsp+A9h] [xbp-27h]
  __int64 v57; // [xsp+B1h] [xbp-1Fh]
  __int64 v58; // [xsp+B9h] [xbp-17h]
  __int16 v59; // [xsp+C1h] [xbp-Fh]
  __int64 v60; // [xsp+C3h] [xbp-Dh]

  sub_14044D060();
  v36 = 0;
  v0 = pZwQuerySystemInformation(5, &v36, 0, &v36);
  if ( (_DWORD)v0 == -1073741820 )
  {
    while ( 1 )
    {
      v36 += 1024;
      v0 = off_1404634A8(1, v36, 17730);
      v1 = (unsigned int *)v0;
      v46 = v0;
      if ( v0 == 0 )
        break;
      v0 = pZwQuerySystemInformation(5, v0, v36, &v36);
      v2 = v0;
      if ( (v0 & 0x80000000) != 0 )
        v0 = off_140463348(v1, 0);
      if ( v2 != -1073741820 )
      {
        if ( (v2 & 0x80000000) == 0 )
        {
          v3 = off_140463478(*(_QWORD *)off_140463238);
          v4 = v37;
          j = v37;
          v6 = v3;
          v40 = &unk_140463610;
          v7 = dword_140463CA8;
          v42 = v3;
          for ( i = v1; *((_QWORD *)i + 10) != v6 && v7 != 0; i = (unsigned int *)((char *)i + *i) )
          {
LABEL_56:
            if ( *i == 0 )
            {
LABEL_60:
              byte_140459010 = 0;
              v34 = v7 + 1;
              if ( v7 == 99 )
                v34 = 0;
              dword_140463CA8 = v34;
              goto LABEL_63;
            }
          }
          v38 = 0;
          v9 = 0;
          v41 = 0;
          v10 = 0;
          v3 = off_1404631C0(v3);
          v11 = 0;
          v12 = v3;
          v45 = v3;
          while ( 2 )
          {
            if ( v11 < i[1] )
            {
              if ( *(_QWORD *)&i[20 * v11 + 76] != v12 )
                goto LABEL_29;
              goto LABEL_53;
            }
            for ( j = 0; ; j += 4 )
            {
              if ( j >= 0x10000 )
              {
                v7 = dword_140463CA8;
                if ( dword_140463CA8 != 0 )
                  goto LABEL_60;
                v6 = v42;
                goto LABEL_56;
              }
              v3 = off_140463750(j, &v38);
              if ( (v3 & 0x80000000) == 0 )
                break;
LABEL_41:
              v4 = v37;
            }
            if ( off_140463718(v38) != *((_QWORD *)i + 10) )
              goto LABEL_40;
            if ( v12 == j )
              goto LABEL_40;
            v43 = 0;
            if ( (unsigned int)off_140463060(v38, 0, 0, 0, &v43) == 0 )
              goto LABEL_40;
            v13 = i[1];
            for ( k = 0; k < v13; ++k )
            {
              if ( *(_QWORD *)&i[20 * k + 76] == j )
                break;
            }
            if ( k != v13 )
              goto LABEL_40;
            *((_QWORD *)i + 36) = 0;
            v15 = (__int64 (__fastcall *)(__int64, __int64, _QWORD, _QWORD, _QWORD, _QWORD, __int64 *))off_1404633A8;
            *((_QWORD *)i + 34) = MEMORY[0xFFFFF78000000014];
            if ( (v15(v38, 512, 0, 0, *(_QWORD *)off_140463320, 0, &v39) & 0x80000000) == 0 )
            {
              off_140463710(v39, 9, i + 72, 8, 0);
              if ( (off_140463710(v39, 1, v47, 32, 0) & 0x80000000) == 0 )
                *((_QWORD *)i + 34) = v47[0];
              off_140463080(v39);
            }
            v9 = *((_QWORD *)i + 38);
            *((_QWORD *)i + 38) = j;
            v11 = 0;
            v4 = i[1];
            v10 = 1;
            i[1] = 0;
            v41 = v9;
            v37 = v4;
LABEL_29:
            if ( *((_QWORD *)i + 10) == v42 )
            {
              off_140463060(&unk_140463440, 0, 0, 0, 0);
              v16 = g_DriverLoadQueueHead2;
              if ( g_DriverLoadQueueHead2 != 0 )
              {
                v17 = *(_QWORD *)&i[20 * v11 + 72];
                do
                {
                  v18 = *(_QWORD *)(v16 + 1288);
                  if ( v17 >= v18 && v17 < v18 + *(unsigned int *)(v16 + 1296) )
                    break;
                  v16 = *(_QWORD *)(v16 + 1320);
                }
                while ( v16 != 0 );
                if ( v16 != 0 )
                {
                  off_140463760(&unk_140463440, 0);
                  break;
                }
              }
              for ( m = 0; (unsigned int)m < 0xA; ++m )
              {
                v20 = v40[m];
                if ( v20 == 0 )
                  break;
                if ( *(_QWORD *)&i[20 * v11 + 76] == v20 )
                  break;
              }
              if ( (unsigned int)m < 0xA && v40[m] == 0 )
              {
                v21 = &i[20 * v11];
                v48 = 1;
                v49 = *((_QWORD *)v21 + 36);
                if ( (unsigned __int8)off_1404635F8(v49) != 0 )
                {
                  v22 = *((__int64 **)v21 + 36);
                  v23 = v22[1];
                  v24 = v22[2];
                  v25 = v22[3];
                  v50 = *v22;
                  v51 = v23;
                  v26 = v22[4];
                  v27 = v22[5];
                  v52 = v24;
                  v53 = v25;
                  v28 = v22[6];
                  v29 = v22[7];
                  v54 = v26;
                  v55 = v27;
                  v56 = v28;
                  v57 = v29;
                }
                else
                {
                  v50 = 0;
                  v51 = 0;
                  v52 = 0;
                  v53 = 0;
                  v54 = 0;
                  v55 = 0;
                  v56 = 0;
                  v57 = 0;
                }
                v30 = *((_QWORD *)v21 + 34);
                v31 = i[1];
                v58 = MEMORY[0xFFFFF78000000014] - v30;
                v32 = *((_QWORD *)i + 4);
                v59 = v31 - v11 - 1;
                v60 = v30 - v32;
                sub_14044E660(&v48, 91);
                v33 = *((_QWORD *)v21 + 38);
                v12 = v45;
                v40[m] = v33;
              }
              v3 = off_140463760(&unk_140463440, 0);
LABEL_53:
              v9 = v41;
              ++v11;
              v4 = v37;
              continue;
            }
            break;
          }
          v44 = 0;
          v3 = off_140463060(&unk_140463530, 0, 0, 0, &v44);
          if ( (_DWORD)v3 != 0 )
          {
            if ( v10 == 0 )
              goto LABEL_53;
            *((_QWORD *)i + 38) = v9;
            i[1] = v4;
LABEL_40:
            v3 = off_1404633D8(v38);
            goto LABEL_41;
          }
          if ( v10 != 0 )
            off_1404633D8(v38);
LABEL_63:
          v0 = off_140463348(v46, 0);
        }
        return sub_14044D078(v0);
      }
    }
  }
  return sub_14044D078(v0);
}


// === sub_14044F320 @ 0x14044f320 (size=0xb0) ===
// attributes: thunk
__int64 sub_14044F320()
{
  return sub_1401E5AA8();
}


// === BE_CreateProcessNotifyRoutineEx @ 0x14044f3d0 (size=0x35c) ===
__int64 __fastcall BE_CreateProcessNotifyRoutineEx(
        __int64 result,
        __int64 a2,
        _QWORD *a3,
        __int64 a4,
        __int64 a5,
        __int64 a6,
        __int64 a7,
        __int64 a8)
{
  __int64 v8; // x27
  __int64 v9; // x25
  _BYTE *v11; // x0
  _BYTE *v12; // x9
  int v13; // t1
  __int64 v14; // x19
  __int64 v15; // x23
  __int64 v16; // x22
  __int64 v17; // x20
  __int64 v18; // x20
  __int64 v19; // x23
  __int64 v20; // x22
  __int64 v21; // x8
  __int64 v22; // x9
  __int64 v23; // x9
  __int64 v24; // [xsp+10h] [xbp+10h]

  v8 = a2;
  v9 = result;
  v24 = a2;
  if ( a3 != nullptr )
  {
    result = ((__int64 (__fastcall *)(__int64, __int64, _QWORD *, __int64, __int64, __int64, __int64, __int64))off_140463370)(
               result,
               a2,
               a3,
               a4,
               a5,
               a6,
               a7,
               a8);
    if ( dword_140459014 == -1 )
    {
      if ( g_ProtectedProcess == 0 )
      {
        if ( a3[3] != qword_140463278 )
          return result;
        qword_140463CA0 = v9;
        qword_140463278 = v8;
        goto LABEL_46;
      }
    }
    else if ( g_ProtectedProcess == 0 )
    {
      goto LABEL_10;
    }
    if ( a3[2] == g_ProtectedProcessId && (a3[3] == g_ProtectedProcessId || byte_1404631BC == 0) )
    {
LABEL_12:
      v11 = (_BYTE *)off_140463360(v9);
      if ( dword_140459014 == -1 )
      {
        v12 = v11;
        if ( *v11 != 0 )
        {
          do
            v13 = (char)*++v12;
          while ( v13 != 0 );
        }
        if ( (unsigned __int64)(v12 - v11) <= 0x20 )
          v14 = v12 - v11;
        else
          v14 = 32;
        result = sub_14044D0E0(byte_140463680, v11, v14);
        byte_140463680[v14] = 0;
      }
      else
      {
        result = off_140463258(v11, byte_140463680);
        if ( (_DWORD)result != 0 )
          return result;
      }
      if ( g_ProtectedProcess == 0 )
        goto LABEL_46;
LABEL_23:
      off_140463060(&unk_140463440, 0, 0, 0, 0);
      dword_140459014 = 0;
      v15 = 0;
      v16 = qword_1404635C0;
      g_ProtectedProcess = 0;
      g_ProtectedProcessId = 0;
      if ( qword_1404635C0 != 0 )
      {
        do
        {
          if ( *(_DWORD *)(v16 + 1048) == 1 )
          {
            v15 = v16;
            v16 = *(_QWORD *)(v16 + 1064);
          }
          else
          {
            if ( *(_DWORD *)(qword_1404635C0 + 1048) == 0 )
              off_140463290(*(_QWORD *)(qword_1404635C0 + 1056), 0, 0);
            off_140463348(*(_QWORD *)(qword_1404635C0 + 1056), 0);
            v17 = *(_QWORD *)(v16 + 1064);
            if ( v15 != 0 )
            {
              *(_QWORD *)(v15 + 1064) = v17;
              v17 = *(_QWORD *)(v16 + 1064);
            }
            else
            {
              qword_1404635C0 = *(_QWORD *)(v16 + 1064);
            }
            off_140463348(v16, 0);
            v16 = v17;
          }
        }
        while ( v16 != 0 );
        v8 = v24;
      }
      v18 = g_ModuleListHead;
      v19 = 0;
      if ( g_ModuleListHead != 0 )
      {
        do
        {
          v20 = *(_QWORD *)(v18 + 544);
          if ( *(_DWORD *)(v18 + 536) != 0 )
          {
            v19 = v18;
          }
          else
          {
            if ( v19 != 0 )
            {
              *(_QWORD *)(v19 + 544) = v20;
              v20 = *(_QWORD *)(v18 + 544);
            }
            else
            {
              g_ModuleListHead = *(_QWORD *)(v18 + 544);
            }
            if ( v18 == qword_140463270 )
              qword_140463270 = v19;
            off_140463348(v18, 0);
          }
          v18 = v20;
        }
        while ( v20 != 0 );
        v8 = v24;
      }
      result = off_140463760(&unk_140463440, 0);
      if ( a3 != nullptr )
      {
LABEL_46:
        v21 = a3[3];
        v22 = a3[4];
        g_ProtectedProcess = v9;
        byte_1404631BC = 1;
        g_ProtectedProcessId = v8;
        qword_140463418 = 0;
        qword_140463660 = v21;
        qword_140463668 = v22;
        qword_140463040 = 0;
        qword_1404634E0 = 0;
        qword_1404636C0 = 0;
        byte_1404631BD = 0;
        qword_140463528 = 0;
        byte_14046304E = 1;
        return result;
      }
      goto LABEL_47;
    }
LABEL_10:
    if ( qword_140463CA0 == 0 || a3[3] != qword_140463278 )
      return result;
    goto LABEL_12;
  }
  if ( result == g_ProtectedProcess )
    goto LABEL_23;
LABEL_47:
  if ( v9 == qword_140463CA0 )
    v23 = 0;
  else
    v23 = qword_140463CA0;
  qword_140463CA0 = v23;
  return result;
}


// === sub_14044F730 @ 0x14044f730 (size=0x5c0) ===
// attributes: thunk
__int64 sub_14044F730()
{
  return sub_140316FF8();
}


// === sub_14044FCF0 @ 0x14044fcf0 (size=0x60) ===
// attributes: thunk
__int64 sub_14044FCF0()
{
  return sub_14002C29C();
}


// === sub_14044FD50 @ 0x14044fd50 (size=0xe8) ===
// attributes: thunk
__int64 sub_14044FD50()
{
  return sub_14026A2C4();
}


// === sub_140450CC0 @ 0x140450cc0 (size=0xb8) ===
// attributes: thunk
__int64 sub_140450CC0()
{
  return sub_140001A70();
}


// === sub_140450D78 @ 0x140450d78 (size=0x210) ===
__int64 __fastcall sub_140450D78(__int64 a1)
{
  return sub_14034CFEC(a1);
}


// === sub_140450FA0 @ 0x140450fa0 (size=0xc0) ===
// attributes: thunk
__int64 sub_140450FA0()
{
  return sub_14021C484();
}


// === sub_140451060 @ 0x140451060 (size=0x464) ===
__int64 sub_140451060()
{
  __int64 v0; // x22
  __int64 v1; // x0
  __int64 v2; // x9
  unsigned __int16 *v3; // x23
  unsigned int v4; // w19
  unsigned __int64 v5; // x20
  __int64 v6; // x9
  __int64 v7; // x2
  __int64 v8; // x0
  unsigned __int64 v9; // x8
  __int64 (__fastcall *v10)(unsigned __int16 *, _QWORD); // x19
  __int64 v11; // x0
  __int64 v12; // x23
  unsigned int v13; // w19
  unsigned __int64 v14; // x20
  __int64 v15; // x9
  __int64 v16; // x2
  __int64 v17; // x0
  unsigned __int64 v18; // x8
  __int64 (__fastcall *v19)(__int64); // x19
  __int64 v20; // x20
  int v21; // w8
  __int64 v22; // x0
  __int64 v23; // x0
  __int64 v24; // x8
  _WORD *v25; // x9
  int v26; // t1
  void *v27; // x19
  __int64 v28; // x8
  __int64 v29; // x0
  _WORD v31[2]; // [xsp+10h] [xbp-220h] BYREF
  int v32; // [xsp+14h] [xbp-21Ch] BYREF
  __int64 v33; // [xsp+18h] [xbp-218h] BYREF
  unsigned __int16 *v34; // [xsp+20h] [xbp-210h] BYREF
  __int64 v35; // [xsp+28h] [xbp-208h] BYREF
  _WORD v36[256]; // [xsp+30h] [xbp-200h] BYREF

  v0 = sub_14044D060();
  v1 = off_1404636B8(v0);
  if ( v1 != g_ProtectedProcess )
    goto LABEL_41;
  if ( g_ProtectedProcess == 0 )
    goto LABEL_41;
  v2 = *(_QWORD *)(v0 + 16);
  if ( *(_DWORD *)(v2 + 24) != 1 )
    goto LABEL_41;
  if ( (*(_DWORD *)(v2 + 28) & 0x10) == 0 )
    goto LABEL_41;
  off_1404631C0(v1);
  if ( g_ProtectedProcess == 0 )
    goto LABEL_41;
  v33 = 0;
  if ( (off_1404631E8(
          *(_QWORD *)(*(_QWORD *)(v0 + 16) + 16LL),
          *(_QWORD *)(*(_QWORD *)(v0 + 16) + 8LL),
          &v33,
          2,
          v31,
          4,
          &v32,
          0,
          0)
      & 0x80000000) != 0 )
    goto LABEL_36;
  if ( v32 != 2 || v31[0] != 23117 )
  {
LABEL_41:
    v23 = 1;
    return sub_14044D078(v23);
  }
  if ( (off_140463570(*(_QWORD *)(*(_QWORD *)(v0 + 16) + 8LL), &v34) & 0x80000000) != 0 )
  {
    if ( (off_1404633E0(v0, 257, &v35) & 0x80000000) != 0 )
      goto LABEL_36;
    v12 = v35;
    v13 = *(unsigned __int16 *)(v35 + 8);
    v14 = *(unsigned __int16 *)(v35 + 8);
    if ( v13 <= 0x200 )
    {
      v15 = 0;
      v16 = *(unsigned __int16 *)(v35 + 8);
    }
    else
    {
      v15 = (v14 >> 1) - 256;
      v16 = 512;
    }
    v17 = sub_14044D0E0(v36, *(_QWORD *)(v35 + 16) + 2 * v15, v16);
    if ( v13 <= 0x200 )
    {
      v18 = v14 & 0xFFFFFFFFFFFFFFFEuLL;
      if ( (v14 & 0xFFFFFFFFFFFFFFFEuLL) >= 0x202 )
        sub_140457BA8(v17);
    }
    else
    {
      v18 = 512;
    }
    v19 = (__int64 (__fastcall *)(__int64))off_140463260;
    *(_WORD *)((char *)v36 + v18) = 0;
    v11 = v19(v12);
  }
  else
  {
    v3 = v34;
    v4 = *v34;
    v5 = *v34;
    if ( v4 <= 0x200 )
    {
      v6 = 0;
      v7 = *v34;
    }
    else
    {
      v6 = (v5 >> 1) - 256;
      v7 = 512;
    }
    v8 = sub_14044D0E0(v36, *((_QWORD *)v34 + 1) + 2 * v6, v7);
    if ( v4 <= 0x200 )
    {
      v9 = v5 & 0xFFFFFFFFFFFFFFFEuLL;
      if ( (v5 & 0xFFFFFFFFFFFFFFFEuLL) >= 0x202 )
        sub_140457BA8(v8);
    }
    else
    {
      v9 = 512;
    }
    v10 = (__int64 (__fastcall *)(unsigned __int16 *, _QWORD))off_140463348;
    *(_WORD *)((char *)v36 + v9) = 0;
    v11 = v10(v3, 0);
  }
  KeGetCurrentIrql(v11);
  off_140463060(&unk_140463440, 0, 0, 0, 0);
  if ( g_ProtectedProcess == 0 || byte_14046304C == 0 )
    goto LABEL_35;
  v20 = qword_1404635C0;
  if ( qword_1404635C0 == 0 )
  {
LABEL_32:
    v20 = off_1404634A8(1, 1072, 17730);
    if ( v20 != 0 )
    {
      v22 = off_1404634A8(512, 24, 17730);
      *(_QWORD *)(v20 + 1056) = v22;
      if ( v22 != 0 )
      {
        v24 = qword_1404635C0;
        qword_1404635C0 = v20;
        *(_QWORD *)(v20 + 1064) = v24;
        goto LABEL_38;
      }
      off_140463348(v20, 0);
    }
LABEL_35:
    off_140463760(&unk_140463440, 0);
    goto LABEL_36;
  }
  while ( 1 )
  {
    if ( (unsigned int)MEMORY[0x140457CA4](v20 + 514, v36) == 0 )
    {
      v21 = *(_DWORD *)(v20 + 1048);
      if ( v21 == -1 )
        goto LABEL_35;
      if ( v21 >= 2 )
        break;
    }
    v20 = *(_QWORD *)(v20 + 1064);
    if ( v20 == 0 )
      goto LABEL_32;
  }
LABEL_38:
  sub_14044D0E0(
    v20,
    *(_QWORD *)(*(_QWORD *)(*(_QWORD *)(v0 + 16) + 8LL) + 96LL),
    *(unsigned __int16 *)(*(_QWORD *)(*(_QWORD *)(v0 + 16) + 8LL) + 88LL));
  v25 = v36;
  *(_WORD *)(v20 + 2 * ((unsigned __int64)*(unsigned __int16 *)(*(_QWORD *)(*(_QWORD *)(v0 + 16) + 8LL) + 88LL) >> 1)) = 0;
  if ( v36[0] != 0 )
  {
    do
    {
      v26 = (__int16)v25[1];
      ++v25;
    }
    while ( v26 != 0 );
  }
  sub_14044D0E0(v20 + 514, v36, 2 * (v25 - v36 + 1));
  v27 = off_140463280;
  *(_QWORD *)(v20 + 1032) = *(_QWORD *)(*(_QWORD *)(v0 + 16) + 16LL);
  v28 = *(_QWORD *)(*(_QWORD *)(v0 + 16) + 8LL);
  *(_DWORD *)(v20 + 1048) = 0;
  *(_QWORD *)(v20 + 1040) = v28;
  v29 = ((__int64 (__fastcall *)(_QWORD, __int64, _QWORD))v27)(*(_QWORD *)(v20 + 1056), 1, 0);
  KeGetCurrentIrql(v29);
  off_140463760(&unk_140463440, 0);
  off_140463060(*(_QWORD *)(v20 + 1056), 0, 0, 0, 0);
  if ( *(_DWORD *)(v20 + 1048) != -1 )
    goto LABEL_41;
LABEL_36:
  *(_DWORD *)(v0 + 24) = -1073741670;
  v23 = 4;
  return sub_14044D078(v23);
}


// === sub_1404514D8 @ 0x1404514d8 (size=0x140) ===
__int64 __fastcall sub_1404514D8(__int64 a1)
{
  return sub_14002F31C(a1);
}


// === sub_140457C20 @ 0x140457c20 (size=0x78) ===
__int64 __fastcall sub_140457C20(__int64 a1, __int64 a2, __int64 a3, __int64 a4)
{
  int *v5; // x11
  int v9; // w8
  __int64 v10; // x9
  __int64 v11; // x10

  v5 = *(int **)(a4 + 56);
  v9 = *v5;
  if ( *v5 < 0 )
  {
    v10 = *(_QWORD *)(a4 + 8);
    v11 = v9 & 0x7FFFFFFF;
    v9 = *(_DWORD *)(v11 + v10);
    v5 = (int *)(v11 + v10);
  }
  sub_140457C00(a2, a4, &v5[4 * v9 + 1]);
  return MEMORY[0x140457BAC](a1, a2, a3, a4);
}


