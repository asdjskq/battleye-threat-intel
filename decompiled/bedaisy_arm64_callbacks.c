// Hex-Rays 9.5 Decompilation of BEDaisy_arm64.sys (arm64-devirted.sys)

// === BE_ObPreOperationCallback @ 0x14044d670 ===
__int64 BE_ObPreOperationCallback()
{
  __int64 v0; // x1
  __int64 v1; // x24
  int *v2; // x23
  __int64 v3; // x10
  int v4; // w20
  __int64 v5; // x0
  __int64 v6; // x25
  __int64 v7; // x0
  _DWORD *v8; // x26
  __int64 v9; // x0
  __int64 v10; // x25
  __int64 v11; // x0
  __int64 v12; // x0
  __int64 v13; // x0
  __int64 v14; // x0
  __int64 v15; // x0
  __int64 v16; // x0
  __int64 v17; // x1
  __int64 v18; // x2
  __int64 v19; // x3
  __int64 v20; // x4
  __int64 v21; // x5
  __int64 v22; // x0
  __int64 v23; // x0
  __int64 v24; // x0
  __int64 v25; // x1
  __int64 v26; // x2
  __int64 v27; // x3
  __int64 v28; // x4
  __int64 v29; // x5
  __int64 v30; // x0
  __int64 v31; // x0
  __int64 v32; // x0
  __int64 v33; // x1
  __int64 v34; // x2
  __int64 v35; // x3
  __int64 v36; // x4
  __int64 v37; // x5
  __int64 v38; // x0
  __int64 v39; // x0
  __int64 v40; // x23
  __int64 v41; // x25
  __int64 v42; // x20
  __int64 v43; // x20
  __int64 v44; // x25
  __int64 v45; // x23
  int v46; // w8
  __int64 v47; // x0
  __int64 v48; // x0
  int v49; // w9
  __int64 *v50; // x8
  __int64 v51; // x26
  __int64 v52; // x20
  __int64 v53; // x0
  __int64 v54; // x25
  __int64 v55; // x0
  __int64 v56; // x0
  __int64 v57; // x0
  __int64 v58; // x1
  __int64 v59; // x2
  __int64 v60; // x3
  __int64 v61; // x4
  __int64 v62; // x5
  __int64 v63; // x0
  char v65[16]; // [xsp+0h] [xbp-70h] BYREF
  char v66[16]; // [xsp+10h] [xbp-60h] BYREF
  char v67[16]; // [xsp+20h] [xbp-50h] BYREF
  char v68[16]; // [xsp+30h] [xbp-40h] BYREF
  char v69[16]; // [xsp+40h] [xbp-30h] BYREF
  char v70[16]; // [xsp+50h] [xbp-20h] BYREF
  char v71[16]; // [xsp+60h] [xbp-10h] BYREF

  sub_14044D060();
  v1 = v0;
  if ( *(_DWORD *)v0 != 1 && *(_DWORD *)v0 != 2 )
  {
    DbgRaiseAssertionFailure();
    JUMPOUT(0x14044D6B4LL);
  }
  v2 = *(int **)(v0 + 32);
  v3 = *(_QWORD *)(v0 + 16);
  v4 = 0;
  if ( v3 != *(_QWORD *)off_1404633A0 )
  {
    if ( v3 != *(_QWORD *)off_140463320 )
      return sub_14044D078(0);
    v51 = off_140463718(*(_QWORD *)(v0 + 8));
    if ( qword_1404633E8 == v51 || *(_QWORD *)(v1 + 8) == qword_1404631D8 )
    {
LABEL_83:
      if ( v51 == off_140463370() )
        return sub_14044D078(0);
      v8 = (_DWORD *)(v1 + 4);
      if ( (*(_DWORD *)(v1 + 4) & 1) != 0 )
        goto LABEL_91;
      if ( v4 != 0 || off_140463370() != qword_140463660 || ((__int64 (*)(void))off_1404631C0)() != qword_140463668 )
        *v2 &= 0xFFFFFFE7;
      if ( *(_QWORD *)(v1 + 8) != qword_1404631D8 )
        goto LABEL_91;
      goto LABEL_90;
    }
    v52 = off_1404634D0(*(_QWORD *)(v1 + 8));
    v53 = (*(__int64 (__fastcall **)(__int64))((char *)&qword_14046308C + 4))(v52);
    v54 = v53;
    if ( qword_1404635B8 != 0 )
    {
      if ( v53 == qword_1404633E8 )
      {
        if ( dword_140459014 == -1 || (v55 = off_140463360(v52), (unsigned int)off_140463258(v55, &unk_140463680) == 0) )
        {
LABEL_82:
          v4 = 1;
          goto LABEL_83;
        }
      }
      if ( qword_1404635B8 != 0 )
        return sub_14044D078(0);
    }
    if ( qword_140463278 == 0 || v54 != qword_140463278 )
      return sub_14044D078(0);
    goto LABEL_82;
  }
  if ( qword_1404635B8 != *(_QWORD *)(v0 + 8) )
  {
    v5 = (*(__int64 (__fastcall **)(_QWORD))((char *)&qword_14046308C + 4))(*(_QWORD *)(v0 + 8));
    v6 = v5;
    if ( qword_1404635B8 == 0 )
      goto LABEL_11;
    if ( v5 != qword_1404633E8
      || dword_140459014 != -1
      && (v7 = off_140463360(*(_QWORD *)(v1 + 8)), (unsigned int)off_140463258(v7, &unk_140463680) != 0) )
    {
      if ( qword_1404635B8 != 0 )
        return sub_14044D078(0);
LABEL_11:
      if ( qword_140463278 == 0 || v6 != qword_140463278 )
        return sub_14044D078(0);
    }
    v4 = 1;
  }
  byte_14046304D = 1;
  if ( *(_QWORD *)(v1 + 8) == ((__int64 (*)(void))off_140463408)() )
    return sub_14044D078(0);
  v8 = (_DWORD *)(v1 + 4);
  if ( (*(_DWORD *)(v1 + 4) & 1) != 0 )
    goto LABEL_91;
  v9 = off_140463370();
  v10 = v9;
  if ( v4 != 0 )
    goto LABEL_71;
  if ( dword_140459014 != -1
    && dword_140459014 < 3
    && *(_DWORD *)v1 == 1
    && v9 == qword_140463660
    && ((__int64 (*)(void))off_1404631C0)() == qword_140463668 )
  {
    ++dword_140459014;
    goto LABEL_91;
  }
  if ( qword_140463418 == 0 || qword_140463040 == 0 && v10 != qword_140463418 )
  {
    strcpy(v70, "csrss.exe");
    v11 = ((__int64 (*)(void))off_140463408)();
    v12 = off_140463360(v11);
    if ( (unsigned int)off_140463258(v12, v70) == 0 )
    {
      if ( qword_140463418 != 0 )
        v50 = &qword_140463040;
      else
        v50 = &qword_140463418;
      *v50 = v10;
      goto LABEL_90;
    }
  }
  if ( byte_14046304F == 0
    || qword_1404634E0 != 0
    || (*v2 & 0x38) == 0
    || (strcpy(v71, "lsass.exe"),
        v13 = ((__int64 (*)(void))off_140463408)(),
        v14 = off_140463360(v13),
        (unsigned int)off_140463258(v14, v71) != 0) )
  {
    v15 = ((__int64 (*)(void))off_140463408)();
    v16 = (*(__int64 (__fastcall **)(__int64))((char *)&qword_14046308C + 4))(v15);
    if ( v16 == qword_1404633E8 && (*v2 & 0x38) != 0 )
    {
      strcpy(v65, "UnityCrashHand");
      strcpy(v66, "CrashReportCli");
      strcpy(v67, "crashpad_handl");
      v22 = off_140463408(v16, v17, v18, v19, v20, v21);
      v23 = off_140463360(v22);
      v24 = off_140463258(v23, v65);
      if ( (_DWORD)v24 == 0
        || (v30 = off_140463408(v24, v25, v26, v27, v28, v29),
            v31 = off_140463360(v30),
            (_DWORD)(v32 = off_140463258(v31, v66)) == 0)
        || (v38 = off_140463408(v32, v33, v34, v35, v36, v37),
            v39 = off_140463360(v38),
            (_DWORD)(v16 = off_140463258(v39, v67)) == 0) )
      {
        off_140463060(&unk_140463440, 0, 0, 0, 0);
        v40 = qword_1404635C0;
        qword_1404635B8 = 0;
        qword_1404633E8 = 0;
        v41 = 0;
        qword_140463278 = 0;
        while ( v40 != 0 )
        {
          if ( *(_DWORD *)(v40 + 1048) == 1 )
          {
            v41 = v40;
            v40 = *(_QWORD *)(v40 + 1064);
          }
          else
          {
            if ( *(_DWORD *)(qword_1404635C0 + 1048) == 0 )
              off_140463290(*(_QWORD *)(qword_1404635C0 + 1056), 0, 0);
            off_140463348(*(_QWORD *)(qword_1404635C0 + 1056), 0);
            v42 = *(_QWORD *)(v40 + 1064);
            if ( v41 != 0 )
            {
              *(_QWORD *)(v41 + 1064) = v42;
              v42 = *(_QWORD *)(v40 + 1064);
            }
            else
            {
              qword_1404635C0 = *(_QWORD *)(v40 + 1064);
            }
            off_140463348(v40, 0);
            v40 = v42;
          }
        }
        v43 = qword_140463050;
        v44 = 0;
        if ( qword_140463050 != 0 )
        {
          do
          {
            v45 = *(_QWORD *)(v43 + 544);
            if ( *(_DWORD *)(v43 + 536) != 0 )
            {
              v44 = v43;
            }
            else
            {
              if ( v44 != 0 )
              {
                *(_QWORD *)(v44 + 544) = v45;
                v45 = *(_QWORD *)(v43 + 544);
              }
              else
              {
                qword_140463050 = *(_QWORD *)(v43 + 544);
              }
              if ( v43 == qword_140463270 )
                qword_140463270 = v44;
              off_140463348(v43, 0);
            }
            v43 = v45;
          }
          while ( v45 != 0 );
        }
        off_140463760(&unk_140463440, 0);
        goto LABEL_91;
      }
    }
    if ( *(_DWORD *)v1 != 1 && (v10 == qword_140463418 || v10 == qword_140463040) )
      goto LABEL_90;
    strcpy(v68, "BlackCipher64.");
    v46 = *v2;
    strcpy(v69, "VeiledExperts-");
    if ( (v46 & 0x43A) != 0 && qword_1404636C0 == 0 )
    {
      v47 = off_140463408(v16, v17, v18, v19, v20, v21);
      v48 = off_140463360(v47);
      if ( (unsigned int)off_140463258(v48, v68) == 0 && (unsigned int)off_140463258(&unk_140463680, v69) == 0 )
      {
        qword_1404636C0 = v10;
        v49 = -43;
LABEL_66:
        *v2 &= v49;
        goto LABEL_91;
      }
    }
LABEL_71:
    v49 = -1083;
    goto LABEL_66;
  }
  qword_1404634E0 = v10;
LABEL_90:
  *v2 &= ~2u;
LABEL_91:
  if ( (*v8 & 1) == 0 )
  {
    v56 = off_140463370();
    v57 = off_1404631C0(v56);
    v63 = off_140463408(v57, v58, v59, v60, v61, v62);
    off_140463360(v63);
    if ( *(_QWORD *)(v1 + 16) == *(_QWORD *)off_1404633A0 )
      ((void (__fastcall *)(_QWORD))off_140463478)(*(_QWORD *)(v1 + 8));
    else
      off_140463718(*(_QWORD *)(v1 + 8));
  }
  return sub_14044D078(0);
}


// === BE_LoadImageNotifyRoutine @ 0x14044e230 ===
__int64 __fastcall BE_LoadImageNotifyRoutine(__int64 result, __int64 a2, __int64 a3)
{
  unsigned __int16 *v3; // x20
  __int64 v5; // x21
  __int64 v6; // x9
  int v7; // t1
  unsigned __int64 v8; // x24
  __int64 v9; // x0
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
  __int64 v21; // x0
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
    if ( a2 == qword_1404633E8 && qword_1404635B8 != 0 )
    {
      off_140463060(&unk_140463440, 0, 0, 0, 0);
      v5 = qword_140463050;
      if ( qword_140463050 == 0 )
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
          && (unsigned __int8)sub_14044E1E0(v5) == 0 )
        {
          break;
        }
        v5 = *(_QWORD *)(v5 + 544);
      }
      while ( v5 != 0 );
      if ( v5 == 0 )
      {
LABEL_12:
        v9 = ((__int64 (__fastcall *)(__int64, __int64, __int64))off_1404634A8)(1, 552, 17730);
        v5 = v9;
        if ( v9 == 0 )
        {
LABEL_30:
          v18 = off_140463760(&unk_140463440, 0);
          v19 = ((__int64 (__fastcall *)(__int64))off_140463370)(v18);
          v20 = off_1404631C0(v19);
          return KeGetCurrentIrql(v20);
        }
        sub_14044D420(v9, 0, 552);
        if ( qword_140463050 != 0 )
          *(_QWORD *)(qword_140463270 + 544) = v5;
        else
          qword_140463050 = v5;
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
      v21 = ((__int64 (__fastcall *)(__int64, __int64, __int64))off_1404634A8)(1, 1328, 17730);
      v22 = v21;
      if ( v21 != 0 )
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
        if ( qword_1404631F0 != 0 )
          *((_QWORD *)off_1404631E0 + 165) = v22;
        else
          qword_1404631F0 = v22;
        off_1404631E0 = (_UNKNOWN *)v22;
        if ( qword_140463548 != 0 )
          *((_QWORD *)off_140463580 + 165) = v22;
        else
          qword_140463548 = v22;
        off_140463580 = (_UNKNOWN *)v22;
        off_140463760(&unk_140463440, 0);
      }
      return off_140463348(v29, 0);
    }
  }
  return result;
}


// === BE_CreateThreadNotifyRoutine @ 0x14044e810 ===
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
  if ( v0 == qword_1404633E8 && qword_1404635B8 != 0 && v1 != 0 )
  {
    CurrentThread = KeGetCurrentThread();
    v0 = off_140463718(CurrentThread);
    if ( v0 != qword_1404633E8 )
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
            v5 = qword_140463050;
            if ( qword_140463050 == 0 )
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


// === BE_CreateProcessNotifyRoutineEx @ 0x14044f3d0 ===
__int64 __fastcall BE_CreateProcessNotifyRoutineEx(__int64 result, __int64 a2, _QWORD *a3)
{
  __int64 v3; // x27
  __int64 v4; // x25
  _BYTE *v6; // x0
  _BYTE *v7; // x9
  int v8; // t1
  __int64 v9; // x19
  __int64 v10; // x23
  __int64 v11; // x22
  __int64 v12; // x20
  __int64 v13; // x20
  __int64 v14; // x23
  __int64 v15; // x22
  __int64 v16; // x8
  __int64 v17; // x9
  __int64 v18; // x9

  v3 = a2;
  v4 = result;
  if ( a3 != nullptr )
  {
    result = off_140463370();
    if ( dword_140459014 == -1 )
    {
      if ( qword_1404635B8 == 0 )
      {
        if ( a3[3] != qword_140463278 )
          return result;
        qword_140463CA0 = v4;
        qword_140463278 = v3;
        goto LABEL_46;
      }
    }
    else if ( qword_1404635B8 == 0 )
    {
      goto LABEL_10;
    }
    if ( a3[2] == qword_1404633E8 && (a3[3] == qword_1404633E8 || byte_1404631BC == 0) )
    {
LABEL_12:
      v6 = (_BYTE *)off_140463360(v4);
      if ( dword_140459014 == -1 )
      {
        v7 = v6;
        if ( *v6 != 0 )
        {
          do
            v8 = (char)*++v7;
          while ( v8 != 0 );
        }
        if ( (unsigned __int64)(v7 - v6) <= 0x20 )
          v9 = v7 - v6;
        else
          v9 = 32;
        result = sub_14044D0E0(byte_140463680, v6, v9);
        byte_140463680[v9] = 0;
      }
      else
      {
        result = off_140463258(v6, byte_140463680);
        if ( (_DWORD)result != 0 )
          return result;
      }
      if ( qword_1404635B8 == 0 )
        goto LABEL_46;
LABEL_23:
      off_140463060(&unk_140463440, 0, 0, 0, 0);
      dword_140459014 = 0;
      v10 = 0;
      v11 = qword_1404635C0;
      qword_1404635B8 = 0;
      qword_1404633E8 = 0;
      if ( qword_1404635C0 != 0 )
      {
        do
        {
          if ( *(_DWORD *)(v11 + 1048) == 1 )
          {
            v10 = v11;
            v11 = *(_QWORD *)(v11 + 1064);
          }
          else
          {
            if ( *(_DWORD *)(qword_1404635C0 + 1048) == 0 )
              off_140463290(*(_QWORD *)(qword_1404635C0 + 1056), 0, 0);
            off_140463348(*(_QWORD *)(qword_1404635C0 + 1056), 0);
            v12 = *(_QWORD *)(v11 + 1064);
            if ( v10 != 0 )
            {
              *(_QWORD *)(v10 + 1064) = v12;
              v12 = *(_QWORD *)(v11 + 1064);
            }
            else
            {
              qword_1404635C0 = *(_QWORD *)(v11 + 1064);
            }
            off_140463348(v11, 0);
            v11 = v12;
          }
        }
        while ( v11 != 0 );
        v3 = a2;
      }
      v13 = qword_140463050;
      v14 = 0;
      if ( qword_140463050 != 0 )
      {
        do
        {
          v15 = *(_QWORD *)(v13 + 544);
          if ( *(_DWORD *)(v13 + 536) != 0 )
          {
            v14 = v13;
          }
          else
          {
            if ( v14 != 0 )
            {
              *(_QWORD *)(v14 + 544) = v15;
              v15 = *(_QWORD *)(v13 + 544);
            }
            else
            {
              qword_140463050 = *(_QWORD *)(v13 + 544);
            }
            if ( v13 == qword_140463270 )
              qword_140463270 = v14;
            off_140463348(v13, 0);
          }
          v13 = v15;
        }
        while ( v15 != 0 );
        v3 = a2;
      }
      result = off_140463760(&unk_140463440, 0);
      if ( a3 != nullptr )
      {
LABEL_46:
        v16 = a3[3];
        v17 = a3[4];
        qword_1404635B8 = v4;
        byte_1404631BC = 1;
        qword_1404633E8 = v3;
        qword_140463418 = 0;
        qword_140463660 = v16;
        qword_140463668 = v17;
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
  if ( result == qword_1404635B8 )
    goto LABEL_23;
LABEL_47:
  if ( v4 == qword_140463CA0 )
    v18 = 0;
  else
    v18 = qword_140463CA0;
  qword_140463CA0 = v18;
  return result;
}


// === BE_CheckModuleEntryHelper @ 0x14044e1e0 ===
bool __fastcall BE_CheckModuleEntryHelper(unsigned __int16 **a1)
{
  return **a1 == 23117;
}


