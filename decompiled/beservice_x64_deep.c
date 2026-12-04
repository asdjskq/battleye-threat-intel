// Hex-Rays 9.5 Deep Decompilation of BEService.exe (top 20 .text functions)

// === sub_14000EDB7 @ 0x14000edb7 (size=0x317f) ===
void __fastcall sub_14000EDB7(int a1, int a2, int a3, int a4)
{
  sub_142E69414(a1, a2, a3, a4);
  __asm { jmp     rdi }
}


// === sub_14000C9BC @ 0x14000c9bc (size=0x1324) ===
void sub_14000C9BC()
{
  __int64 v0; // rax

  if ( qword_140057810 == 0 )
  {
    v0 = sub_142E94CEF(&unk_14004D0D0, 13, 0x4E034555EB1DFB7ELL, &unk_14004D090, 13, 0x5E8F45F97D90C9C1LL);
    if ( v0 != 0 )
      qword_140057810 = __ROL8__(v0 ^ 0x2955D78E38DD028ALL, 10) + 0x2955D78E38DD028ALL;
  }
  sub_142E45C0D();
  __asm { jmp     rcx }
}


// === sub_14000B6F5 @ 0x14000b6f5 (size=0x12c7) ===
void __fastcall sub_14000B6F5(int a1, int a2, int a3, int a4)
{
  __int64 v4; // kr00_8

  v4 = sub_14000B3E0(a1, a2, a3, a4);
  __asm { jmp     rax }
}


// === sub_14002DE5C @ 0x14002de5c (size=0x127f) ===
__int64 __fastcall sub_14002DE5C(__int64 a1, int a2, int a3, __int64 a4, __int64 a5, __int64 a6)
{
  unsigned int v9; // r15d
  int v10; // eax
  const char *v11; // r8
  int v12; // eax
  int v13; // eax
  int v14; // eax
  int v15; // eax
  unsigned int v16; // r12d
  double v17; // xmm0_8
  unsigned __int64 v18; // rdi
  unsigned int v19; // edx
  __int64 v20; // r8
  unsigned int v21; // r11d
  unsigned int v22; // r8d
  bool v23; // zf
  int v24; // ecx
  int v25; // ecx
  unsigned int v26; // r14d
  __int64 v27; // r9
  __int64 v28; // rax
  __int64 v29; // rcx
  int v30; // r10d
  int v31; // edx
  __int64 i; // rcx
  __int64 v33; // r9
  unsigned int v34; // r11d
  unsigned int v35; // r8d
  int v36; // ecx
  int v37; // ecx
  __int64 v38; // r10
  __int64 v39; // rax
  __int64 v40; // rcx
  int v41; // r9d
  int v42; // edx
  __int64 j; // rcx
  __int64 v44; // r8
  int v45; // eax
  int v46; // eax
  unsigned int v47; // eax
  __int64 v48; // r10
  __int64 v49; // r8
  int v50; // r9d
  unsigned int v51; // ecx
  __int64 v52; // rdi
  int v53; // eax
  int v54; // eax
  unsigned int v55; // ecx
  unsigned __int64 v56; // r8
  unsigned int v57; // r12d
  unsigned int v58; // eax
  int v59; // ecx
  __int64 v60; // rax
  __int64 v61; // rcx
  __int64 v62; // rsi
  __int64 v63; // rdi
  __int64 v64; // rbx
  unsigned int v65; // r9d
  unsigned int v66; // eax
  __int64 v67; // r10
  __int64 v68; // r8
  int v69; // r9d
  unsigned int v70; // ecx
  __int64 v71; // r10
  __int64 v72; // r9
  unsigned __int64 v73; // rcx
  char v74; // al
  __int64 v75; // rbx
  __int64 v76; // r9
  unsigned __int64 v77; // rcx
  unsigned int v78; // ebx
  unsigned int *v79; // rcx
  unsigned int *v80; // rdx
  __int64 v81; // r10
  __int64 v82; // rsi
  unsigned __int64 v83; // r11
  __int64 v84; // rbx
  __int64 v85; // rax
  unsigned __int64 v86; // rdx
  __int64 v87; // rdx
  unsigned __int64 v88; // rcx
  unsigned int v89; // ecx
  unsigned int v90; // eax
  __int64 v91; // r9
  unsigned __int64 v92; // rcx
  unsigned int v93; // ecx
  unsigned int v94; // eax
  int v95; // ecx
  __int64 v96; // rax
  __int64 v97; // rcx
  __int64 v98; // rsi
  __int64 v99; // rdi
  __int64 v100; // rbx
  unsigned int v101; // r9d
  __int64 v102; // r10
  __int64 v103; // r9
  unsigned __int64 v104; // rcx
  char v105; // al
  __int64 v106; // rbx
  __int64 v107; // r9
  unsigned __int64 v108; // rcx
  unsigned int v109; // ebx
  unsigned int *v110; // rcx
  unsigned int *v111; // rdx
  __int64 v112; // r10
  __int64 v113; // rsi
  unsigned __int64 v114; // r11
  __int64 v115; // rbx
  __int64 v116; // rax
  unsigned __int64 v117; // rdx
  __int64 v118; // rdx
  unsigned __int64 v119; // rcx
  unsigned int v120; // ecx
  unsigned int v121; // eax
  __int64 v122; // r9
  unsigned __int64 v123; // rcx
  _BYTE *v124; // rsi
  _BYTE *v125; // rbx
  __int64 v126; // r9
  unsigned __int64 v127; // r8
  int v128; // eax
  int v129; // r10d
  unsigned __int64 v130; // r8
  __int64 v131; // r9
  unsigned __int64 v132; // r8
  unsigned int v133; // eax
  __int64 v134; // rdi
  _BYTE *v135; // rdi
  char v136; // si
  unsigned int v137; // r9d
  unsigned __int64 v138; // r8
  __int64 v139; // r10
  unsigned __int64 v140; // rcx
  unsigned int v141; // r8d
  unsigned int k; // r9d
  char v143; // cl
  __int64 v144; // rax
  unsigned int v146; // [rsp+38h] [rbp-D0h]
  unsigned int v147; // [rsp+38h] [rbp-D0h]
  unsigned int v148; // [rsp+3Ch] [rbp-CCh]
  unsigned int v149; // [rsp+40h] [rbp-C8h]
  unsigned int v150; // [rsp+44h] [rbp-C4h] BYREF
  unsigned int *v151; // [rsp+48h] [rbp-C0h]
  int v152; // [rsp+50h] [rbp-B8h]
  int v153; // [rsp+54h] [rbp-B4h] BYREF
  int v154; // [rsp+58h] [rbp-B0h] BYREF
  unsigned int v155; // [rsp+60h] [rbp-A8h] BYREF
  unsigned int v156; // [rsp+64h] [rbp-A4h]
  unsigned int *v157; // [rsp+68h] [rbp-A0h]
  char v158[8]; // [rsp+70h] [rbp-98h] BYREF
  __int64 v159; // [rsp+78h] [rbp-90h]
  unsigned int *v160; // [rsp+80h] [rbp-88h]
  __int64 v161; // [rsp+88h] [rbp-80h]
  __int64 v162; // [rsp+90h] [rbp-78h]
  unsigned int v163; // [rsp+98h] [rbp-70h] BYREF
  _DWORD v164[115]; // [rsp+9Ch] [rbp-6Ch] BYREF
  unsigned int v165; // [rsp+268h] [rbp+160h] BYREF
  _DWORD v166[115]; // [rsp+26Ch] [rbp+164h] BYREF
  unsigned int v167; // [rsp+438h] [rbp+330h]
  unsigned int v168; // [rsp+43Ch] [rbp+334h] BYREF
  int v169; // [rsp+440h] [rbp+338h]
  unsigned int v170; // [rsp+608h] [rbp+500h]
  _DWORD v171[115]; // [rsp+60Ch] [rbp+504h] BYREF

  v161 = a5;
  v162 = a4;
  v153 = a3;
  sub_1400307F0(v158);
  v9 = 1;
  if ( (v158[0] & 0x1F) == 0x1F )
  {
    LOBYTE(v159) = 0;
  }
  else
  {
    sub_140030880(v158);
    LOBYTE(v159) = 1;
  }
  *(_QWORD *)(a4 + 8) = a5;
  v10 = 32;
  if ( a1 < 0 )
    v10 = 45;
  v154 = 0;
  *(_DWORD *)a4 = v10;
  sub_140030780(&v154, 0, 0);
  if ( (((unsigned __int64)a1 >> 52) & 0x7FF) != 0 )
  {
    if ( (((unsigned __int64)a1 >> 52) & 0x7FF) != 0x7FF )
      goto LABEL_28;
    if ( (a1 & 0xFFFFFFFFFFFFFLL) != 0 )
    {
      if ( a1 < 0 && (a1 & 0xFFFFFFFFFFFFFLL) == 0x8000000000000LL )
        v12 = 4;
      else
        v12 = ((a1 & 0x8000000000000LL) == 0) | 2;
    }
    else
    {
      v12 = 1;
    }
    *(_DWORD *)(a4 + 4) = 1;
    v13 = v12 - 1;
    if ( v13 == 0 )
    {
      if ( (unsigned int)sub_140023470(a5, a6, "1#INF") == 0 )
      {
        v9 = 0;
        goto LABEL_306;
      }
      goto LABEL_309;
    }
    v14 = v13 - 1;
    if ( v14 != 0 )
    {
      v15 = v14 - 1;
      if ( v15 != 0 )
      {
        if ( v15 != 1 )
          goto LABEL_28;
        v11 = "1#IND";
      }
      else
      {
        v11 = "1#SNAN";
      }
    }
    else
    {
      v11 = "1#QNAN";
    }
LABEL_22:
    if ( (unsigned int)sub_140023470(a5, a6, v11) == 0 )
      goto LABEL_306;
LABEL_309:
    sub_1400238D8(0, 0, 0, 0, 0);
    JUMPOUT(0x14002F0DALL);
  }
  if ( (a1 & 0xFFFFFFFFFFFFFLL) == 0 || (v154 & 0x1000000) != 0 )
  {
    *(_DWORD *)(a4 + 4) = 0;
    v11 = (const char *)&unk_14003ADDC;
    goto LABEL_22;
  }
LABEL_28:
  v150 = 0;
  v156 = 524319;
  sub_140030780(&v155, 0, 0);
  sub_140030780(&v150, 524319, v156);
  v150 = a2 + 1;
  v16 = ((a1 & 0x7FFFFFFFFFFFFFFFuLL) >> 52) + 2 - ((a1 & 0x7FFFFFFFFFFFFFFFuLL) >> 52 != 0);
  sub_1400309B0(-(__int64)((a1 & 0x7FFFFFFFFFFFFFFFuLL) >> 52));
  v17 = sub_1400308E0();
  v164[0] = a1;
  v18 = ((a1 & 0xFFFFFFFFFFFFFLL) + (-(__int64)((a1 & 0x7FFFFFFFFFFFFFFFuLL) >> 52 != 0) & 0x10000000000000uLL)) >> 32;
  v164[1] = v18;
  v148 = (((int)v17 - 0x7FFFFFFF) & 0xFFFFFFFE) != 0 ? (int)v17 : 0;
  v19 = ((_DWORD)v18 != 0) + 1;
  v163 = v19;
  if ( v16 < 0x434 )
  {
    if ( v16 != 54 )
    {
      v169 = 0x100000;
      v168 = 0;
      v167 = 2;
      if ( (_DWORD)v18 != 0 )
      {
        v44 = 0;
        while ( *(&v168 + v44) == v164[v44] )
        {
          v44 = (unsigned int)(v44 + 1);
          if ( (_DWORD)v44 == 2 )
          {
            LODWORD(v151) = 0;
            v23 = !_BitScanReverse((unsigned int *)&v45, v18);
            if ( v23 )
              v46 = 0;
            else
              v46 = v45 + 1;
            v26 = v19 + ((unsigned int)(32 - v46) < 2);
            if ( v26 <= 0x73 )
            {
              v47 = v26 - 1;
              if ( v26 != 0 )
              {
                while ( 1 )
                {
                  v48 = v47;
                  v49 = v47 - 1;
                  v50 = v47 >= v19 ? 0 : v164[v47];
                  v51 = (unsigned int)v49 >= v19 ? 0 : v164[v49];
                  --v47;
                  v164[v48] = (4 * v50) | (v51 >> 30);
                  if ( (_DWORD)v49 == -1 )
                    break;
                  v19 = v163;
                }
              }
              v163 = v26;
            }
            else
            {
              v167 = 0;
              v163 = 0;
              sub_14002F0DC(v164, 460, &v168, 0);
              v26 = v163;
            }
            v52 = (1078 - v16) >> 5;
            sub_1400189C0(&v168, 0, 4 * v52);
            *(&v168 + v52) = 1 << ((54 - v16) & 0x1F);
            goto LABEL_101;
          }
        }
      }
    }
    LODWORD(v151) = 0;
    v23 = !_BitScanReverse((unsigned int *)&v53, *(_DWORD *)((char *)v164 + ((_DWORD)v18 != 0 ? 4 : 0)));
    if ( v23 )
      v54 = 0;
    else
      v54 = v53 + 1;
    v26 = v19 + (v54 == 32);
    if ( v26 <= 0x73 )
    {
      v66 = v26 - 1;
      if ( v26 != 0 )
      {
        while ( 1 )
        {
          v67 = v66;
          v68 = v66 - 1;
          v69 = v66 >= v19 ? 0 : v164[v66];
          v70 = (unsigned int)v68 >= v19 ? 0 : v164[v68];
          --v66;
          v164[v67] = (2 * v69) | (v70 >> 31);
          if ( (_DWORD)v68 == -1 )
            break;
          v19 = v163;
        }
      }
    }
    else
    {
      v26 = 0;
    }
    v163 = v26;
    v52 = (1077 - v16) >> 5;
    sub_1400189C0(&v168, 0, 4 * v52);
    *(&v168 + v52) = 1 << ((53 - v16) & 0x1F);
LABEL_101:
    v33 = 4LL * (unsigned int)(v52 + 1);
    v165 = v52 + 1;
    v167 = v52 + 1;
  }
  else
  {
    v169 = 0x100000;
    v168 = 0;
    v167 = 2;
    if ( (_DWORD)v18 != 0 )
    {
      v20 = 0;
      while ( *(&v168 + v20) == v164[v20] )
      {
        v20 = (unsigned int)(v20 + 1);
        if ( (_DWORD)v20 == 2 )
        {
          LODWORD(v151) = 0;
          v21 = (v16 - 1074) & 0x1F;
          v22 = (v16 - 1074) >> 5;
          v23 = !_BitScanReverse((unsigned int *)&v24, v164[(_DWORD)v18 != 0]);
          if ( v23 )
            v25 = 0;
          else
            v25 = v24 + 1;
          if ( v19 + v22 > 0x73 || (v26 = v22 + v19 + (v21 > 32 - v25)) > 0x73 )
          {
            v167 = 0;
            v163 = 0;
            sub_14002F0DC(v164, 460, &v168, 0);
            v26 = v163;
          }
          else
          {
            v27 = v26 - 1;
            if ( (_DWORD)v27 != v22 - 1 )
            {
              while ( 1 )
              {
                v28 = (unsigned int)v27 - v22;
                v29 = (unsigned int)(v28 - 1);
                v30 = (unsigned int)v28 >= v19 ? 0 : v164[v28];
                v31 = (unsigned int)v29 >= v19 ? 0 : v164[v29];
                v164[v27] = ((((unsigned int)(1LL << (32 - ((v16 - 50) & 0x1F))) - 1) & v30) << v21)
                          | ((~((unsigned int)(1LL << (32 - ((v16 - 50) & 0x1F))) - 1) & v31) >> (32 - v21));
                v27 = (unsigned int)(v27 - 1);
                if ( (_DWORD)v27 == v22 - 1 )
                  break;
                v19 = v163;
              }
              v9 = 1;
            }
            for ( i = 0; (_DWORD)i != v22; i = (unsigned int)(i + 1) )
              v164[i] = 0;
            v163 = v26;
          }
          v168 = 4;
          goto LABEL_53;
        }
      }
    }
    LODWORD(v151) = 0;
    v34 = (v16 - 1075) & 0x1F;
    v35 = (v16 - 1075) >> 5;
    v23 = !_BitScanReverse((unsigned int *)&v36, v164[(_DWORD)v18 != 0]);
    if ( v23 )
      v37 = 0;
    else
      v37 = v36 + 1;
    if ( v19 + v35 > 0x73 || (v26 = v35 + v19 + (v34 > 32 - v37)) > 0x73 )
    {
      v167 = 0;
      v163 = 0;
      sub_14002F0DC(v164, 460, &v168, 0);
      v26 = v163;
    }
    else
    {
      v38 = v26 - 1;
      if ( (_DWORD)v38 != v35 - 1 )
      {
        while ( 1 )
        {
          v39 = (unsigned int)v38 - v35;
          v40 = (unsigned int)(v39 - 1);
          v41 = (unsigned int)v39 >= v19 ? 0 : v164[v39];
          v42 = (unsigned int)v40 >= v19 ? 0 : v164[v40];
          v164[v38] = ((((unsigned int)(1LL << (32 - ((v16 - 51) & 0x1F))) - 1) & v41) << v34)
                    | ((~((unsigned int)(1LL << (32 - ((v16 - 51) & 0x1F))) - 1) & v42) >> (32 - v34));
          v38 = (unsigned int)(v38 - 1);
          if ( (_DWORD)v38 == v35 - 1 )
            break;
          v19 = v163;
        }
        v9 = 1;
      }
      for ( j = 0; (_DWORD)j != v35; j = (unsigned int)(j + 1) )
        v164[j] = 0;
      v163 = v26;
    }
    v168 = 2;
LABEL_53:
    v169 = 0;
    v33 = 4;
    v167 = 1;
    v165 = 1;
  }
  sub_14002F0DC(v166, 460, &v168, v33);
  v55 = v148;
  v56 = 0x140000000uLL;
  if ( (v148 & 0x80000000) != 0 )
  {
    v93 = -v148;
    LODWORD(v151) = -v148;
    v94 = -v148 / 0xA;
    v149 = v94;
    if ( v94 == 0 )
    {
LABEL_247:
      v120 = v93 % 0xA;
      if ( v120 == 0 )
        goto LABEL_259;
      v121 = dword_14003ADB8[v120 - 1];
      if ( v121 == 0 )
        goto LABEL_257;
      if ( v121 == 1 || v26 == 0 )
        goto LABEL_259;
      LODWORD(v56) = 0;
      v122 = 0;
      do
      {
        v123 = (unsigned int)v56 + v121 * (unsigned __int64)(unsigned int)v164[v122];
        v164[v122] = v123;
        v56 = HIDWORD(v123);
        v122 = (unsigned int)(v122 + 1);
      }
      while ( (_DWORD)v122 != v26 );
      if ( HIDWORD(v123) == 0 )
      {
        v26 = v163;
        goto LABEL_259;
      }
      if ( v163 >= 0x73 )
        goto LABEL_257;
      v164[v163] = HIDWORD(v123);
      v26 = v163 + 1;
      goto LABEL_258;
    }
    while ( 1 )
    {
      v95 = v94;
      if ( v94 > 0x26 )
        v95 = 38;
      v152 = v95;
      v96 = (unsigned int)(v95 - 1);
      v97 = (unsigned __int8)byte_14003AD22[4 * v96];
      v98 = (unsigned __int8)byte_14003AD23[4 * v96];
      v99 = (unsigned int)v96;
      v100 = 4 * v97;
      v167 = v98 + v97;
      sub_1400189C0(&v168, 0, 4 * v97);
      sub_14001C220(
        (char *)&v168 + v100,
        (char *)&unk_14003A410 + 4 * (unsigned __int16)word_14003AD20[2 * v99],
        4 * v98);
      v101 = v167;
      if ( v167 > 1 )
      {
        if ( v26 > 1 )
        {
          v109 = v26;
          v110 = &v168;
          if ( v167 < v26 )
            v109 = v167;
          else
            v110 = v164;
          v160 = v110;
          v147 = v109;
          v111 = v164;
          if ( v167 >= v26 )
            v111 = &v168;
          v157 = v111;
          if ( v167 < v26 )
            v101 = v26;
          v26 = 0;
          v112 = 0;
          v170 = 0;
          do
          {
            v113 = v110[v112];
            if ( (_DWORD)v113 != 0 )
            {
              LODWORD(v114) = 0;
              v56 = (unsigned int)v112;
              if ( v101 != 0 )
              {
                while ( (_DWORD)v56 != 115 )
                {
                  v115 = (unsigned int)v56;
                  if ( (_DWORD)v56 == v26 )
                  {
                    v171[(unsigned int)v56] = 0;
                    v170 = v56 + 1;
                  }
                  v116 = (unsigned int)(v56 - v112);
                  v56 = (unsigned int)(v56 + 1);
                  v117 = (unsigned int)v171[v115] + (unsigned int)v114 + v113 * v111[v116];
                  v171[v115] = v117;
                  v26 = v170;
                  v114 = HIDWORD(v117);
                  if ( (_DWORD)v56 - (_DWORD)v112 == v101 )
                    break;
                  v111 = v157;
                }
                if ( (_DWORD)v114 != 0 )
                {
                  while ( (_DWORD)v56 != 115 )
                  {
                    v118 = (unsigned int)v56;
                    if ( (_DWORD)v56 == v26 )
                    {
                      v171[(unsigned int)v56] = 0;
                      v170 = v56 + 1;
                    }
                    v56 = (unsigned int)(v56 + 1);
                    v119 = (unsigned int)v114 + (unsigned __int64)(unsigned int)v171[v118];
                    v171[v118] = v119;
                    v26 = v170;
                    LODWORD(v114) = HIDWORD(v119);
                    if ( HIDWORD(v119) == 0 )
                      goto LABEL_234;
                  }
LABEL_257:
                  v26 = 0;
LABEL_258:
                  v163 = v26;
                  goto LABEL_259;
                }
LABEL_234:
                v109 = v147;
              }
              if ( (_DWORD)v56 == 115 )
                goto LABEL_257;
              v110 = v160;
              v111 = v157;
            }
            else if ( (_DWORD)v112 == v26 )
            {
              v171[v112] = 0;
              v26 = v112 + 1;
              v170 = v112 + 1;
            }
            v112 = (unsigned int)(v112 + 1);
          }
          while ( (_DWORD)v112 != v109 );
          v56 = 4LL * v26;
          v163 = v26;
          if ( v56 != 0 )
          {
            if ( v56 > 0x1CC )
            {
              sub_1400189C0(v164, 0, 460);
              *(_DWORD *)sub_140023A60() = 34;
              sub_1400238B8();
            }
            else
            {
              sub_14001C220(v164, v171, v56);
            }
LABEL_242:
            v26 = v163;
          }
          goto LABEL_243;
        }
        v106 = v164[0];
        v56 = 4LL * v167;
        v26 = v167;
        v163 = v167;
        if ( v56 != 0 )
        {
          if ( v56 > 0x1CC )
          {
            sub_1400189C0(v164, 0, 460);
            *(_DWORD *)sub_140023A60() = 34;
            sub_1400238B8();
          }
          else
          {
            sub_14001C220(v164, &v168, v56);
          }
          v26 = v163;
        }
        if ( (_DWORD)v106 == 0 )
        {
LABEL_190:
          v26 = 0;
          goto LABEL_191;
        }
        if ( (_DWORD)v106 == 1 || v26 == 0 )
          goto LABEL_243;
        LODWORD(v56) = 0;
        v107 = 0;
        do
        {
          v108 = (unsigned int)v56 + v106 * (unsigned int)v164[v107];
          v164[v107] = v108;
          v56 = HIDWORD(v108);
          v107 = (unsigned int)(v107 + 1);
        }
        while ( (_DWORD)v107 != v26 );
      }
      else
      {
        if ( v168 == 0 )
          goto LABEL_190;
        if ( v168 == 1 || v26 == 0 )
          goto LABEL_243;
        LODWORD(v56) = 0;
        v102 = v168;
        v103 = 0;
        do
        {
          v104 = (unsigned int)v56 + v102 * (unsigned int)v164[v103];
          v164[v103] = v104;
          v56 = HIDWORD(v104);
          v103 = (unsigned int)(v103 + 1);
        }
        while ( (_DWORD)v103 != v26 );
      }
      if ( (_DWORD)v56 == 0 )
        goto LABEL_242;
      if ( v163 < 0x73 )
      {
        v164[v163] = v56;
        v26 = v163 + 1;
LABEL_191:
        v163 = v26;
LABEL_243:
        v105 = 1;
        goto LABEL_244;
      }
      v26 = 0;
      v163 = 0;
      v105 = 0;
LABEL_244:
      if ( v105 == 0 )
        goto LABEL_257;
      v56 = 0x140000000uLL;
      v23 = v149 == v152;
      v94 = v149 - v152;
      v149 -= v152;
      if ( v23 )
      {
        v93 = (unsigned int)v151;
        goto LABEL_247;
      }
    }
  }
  v57 = v165;
  v58 = v148 / 0xA;
  v146 = v148 / 0xA;
  if ( v148 / 0xA == 0 )
    goto LABEL_174;
  do
  {
    v59 = v58;
    if ( v58 > 0x26 )
      v59 = 38;
    v152 = v59;
    v60 = (unsigned int)(v59 - 1);
    v61 = (unsigned __int8)byte_14003AD22[4 * v60];
    v62 = (unsigned __int8)byte_14003AD23[4 * v60];
    v63 = (unsigned int)v60;
    v64 = 4 * v61;
    v167 = v62 + v61;
    sub_1400189C0(&v168, 0, 4 * v61);
    sub_14001C220((char *)&v168 + v64, (char *)&unk_14003A410 + 4 * (unsigned __int16)word_14003AD20[2 * v63], 4 * v62);
    v65 = v167;
    if ( v167 > 1 )
    {
      if ( v57 > 1 )
      {
        v78 = v57;
        v79 = &v168;
        if ( v167 < v57 )
          v78 = v167;
        else
          v79 = v166;
        v157 = v79;
        v149 = v78;
        v80 = v166;
        if ( v167 >= v57 )
          v80 = &v168;
        v151 = v80;
        if ( v167 < v57 )
          v65 = v57;
        v57 = 0;
        v81 = 0;
        v170 = 0;
        do
        {
          v82 = v79[v81];
          if ( (_DWORD)v82 != 0 )
          {
            LODWORD(v83) = 0;
            v56 = (unsigned int)v81;
            if ( v65 != 0 )
            {
              while ( (_DWORD)v56 != 115 )
              {
                v84 = (unsigned int)v56;
                if ( (_DWORD)v56 == v57 )
                {
                  v171[(unsigned int)v56] = 0;
                  v170 = v56 + 1;
                }
                v85 = (unsigned int)(v56 - v81);
                v56 = (unsigned int)(v56 + 1);
                v86 = (unsigned int)v83 + (unsigned int)v171[v84] + v82 * v80[v85];
                v171[v84] = v86;
                v57 = v170;
                v83 = HIDWORD(v86);
                if ( (_DWORD)v56 - (_DWORD)v81 == v65 )
                  break;
                v80 = v151;
              }
              if ( (_DWORD)v83 != 0 )
              {
                while ( (_DWORD)v56 != 115 )
                {
                  v87 = (unsigned int)v56;
                  if ( (_DWORD)v56 == v57 )
                  {
                    v171[(unsigned int)v56] = 0;
                    v170 = v56 + 1;
                  }
                  v56 = (unsigned int)(v56 + 1);
                  v88 = (unsigned int)v83 + (unsigned __int64)(unsigned int)v171[v87];
                  v171[v87] = v88;
                  v57 = v170;
                  LODWORD(v83) = HIDWORD(v88);
                  if ( HIDWORD(v88) == 0 )
                    goto LABEL_161;
                }
                goto LABEL_183;
              }
LABEL_161:
              v78 = v149;
            }
            if ( (_DWORD)v56 == 115 )
              goto LABEL_183;
            v79 = v157;
            v80 = v151;
          }
          else if ( (_DWORD)v81 == v57 )
          {
            v171[v81] = 0;
            v57 = v81 + 1;
            v170 = v81 + 1;
          }
          v81 = (unsigned int)(v81 + 1);
        }
        while ( (_DWORD)v81 != v78 );
        v56 = 4LL * v57;
        v165 = v57;
        if ( v56 == 0 )
          goto LABEL_170;
        if ( v56 > 0x1CC )
        {
          sub_1400189C0(v166, 0, 460);
          *(_DWORD *)sub_140023A60() = 34;
          sub_1400238B8();
        }
        else
        {
          sub_14001C220(v166, v171, v56);
        }
LABEL_169:
        v57 = v165;
        goto LABEL_170;
      }
      v75 = v166[0];
      v56 = 4LL * v167;
      v57 = v167;
      v165 = v167;
      if ( v56 != 0 )
      {
        if ( v56 > 0x1CC )
        {
          sub_1400189C0(v166, 0, 460);
          *(_DWORD *)sub_140023A60() = 34;
          sub_1400238B8();
        }
        else
        {
          sub_14001C220(v166, &v168, v56);
        }
        v57 = v165;
      }
      if ( (_DWORD)v75 == 0 )
      {
LABEL_108:
        v57 = 0;
        goto LABEL_109;
      }
      if ( (_DWORD)v75 == 1 || v57 == 0 )
        goto LABEL_170;
      LODWORD(v56) = 0;
      v76 = 0;
      do
      {
        v77 = (unsigned int)v56 + v75 * (unsigned int)v166[v76];
        v166[v76] = v77;
        v56 = HIDWORD(v77);
        v76 = (unsigned int)(v76 + 1);
      }
      while ( (_DWORD)v76 != v57 );
    }
    else
    {
      if ( v168 == 0 )
        goto LABEL_108;
      if ( v168 == 1 || v57 == 0 )
        goto LABEL_170;
      LODWORD(v56) = 0;
      v71 = v168;
      v72 = 0;
      do
      {
        v73 = (unsigned int)v56 + v71 * (unsigned int)v166[v72];
        v166[v72] = v73;
        v56 = HIDWORD(v73);
        v72 = (unsigned int)(v72 + 1);
      }
      while ( (_DWORD)v72 != v57 );
    }
    if ( (_DWORD)v56 == 0 )
      goto LABEL_169;
    if ( v165 >= 0x73 )
    {
      v57 = 0;
      v165 = 0;
      v74 = 0;
      goto LABEL_171;
    }
    v166[v165] = v56;
    v57 = v165 + 1;
LABEL_109:
    v165 = v57;
LABEL_170:
    v74 = 1;
LABEL_171:
    if ( v74 == 0 )
      goto LABEL_183;
    v23 = v146 == v152;
    v58 = v146 - v152;
    v146 -= v152;
  }
  while ( !v23 );
  v55 = v148;
  v56 = 0x140000000uLL;
LABEL_174:
  v89 = v55 % 0xA;
  if ( v89 != 0 )
  {
    v90 = dword_14003ADB8[v89 - 1];
    if ( v90 == 0 )
      goto LABEL_183;
    if ( v90 != 1 && v57 != 0 )
    {
      LODWORD(v56) = 0;
      v91 = 0;
      do
      {
        v92 = (unsigned int)v56 + v90 * (unsigned __int64)(unsigned int)v166[v91];
        v166[v91] = v92;
        v56 = HIDWORD(v92);
        v91 = (unsigned int)(v91 + 1);
      }
      while ( (_DWORD)v91 != v57 );
      if ( HIDWORD(v92) != 0 )
      {
        if ( v165 < 0x73 )
        {
          v166[v165] = HIDWORD(v92);
          v57 = v165 + 1;
          goto LABEL_184;
        }
LABEL_183:
        v57 = 0;
LABEL_184:
        v165 = v57;
        goto LABEL_260;
      }
LABEL_259:
      v57 = v165;
    }
  }
LABEL_260:
  v124 = (_BYTE *)v161;
  v125 = (_BYTE *)v161;
  if ( v26 != 0 )
  {
    LODWORD(v56) = 0;
    v126 = 0;
    do
    {
      v127 = (unsigned int)v56 + 10LL * (unsigned int)v164[v126];
      v164[v126] = v127;
      v126 = (unsigned int)(v126 + 1);
      v56 = HIDWORD(v127);
    }
    while ( (_DWORD)v126 != v26 );
    if ( (_DWORD)v56 != 0 )
    {
      if ( v163 >= 0x73 )
        v163 = 0;
      else
        v164[v163++] = v56;
    }
  }
  v128 = sub_14002D9D0(&v163, &v165, v56);
  v129 = v148;
  if ( v128 == 10 )
  {
    v129 = v148 + 1;
    *v124 = 49;
    v125 = v124 + 1;
    if ( v57 != 0 )
    {
      LODWORD(v130) = 0;
      v131 = 0;
      do
      {
        v132 = (unsigned int)v130 + 10LL * (unsigned int)v166[v131];
        v166[v131] = v132;
        v131 = (unsigned int)(v131 + 1);
        v130 = HIDWORD(v132);
      }
      while ( (_DWORD)v131 != v57 );
      if ( (_DWORD)v130 != 0 )
      {
        if ( v165 >= 0x73 )
          v165 = 0;
        else
          v166[v165++] = v130;
      }
    }
  }
  else if ( v128 != 0 )
  {
    v125 = v124 + 1;
    *v124 = v128 + 48;
  }
  else
  {
    v129 = v148 - 1;
  }
  *(_DWORD *)(v162 + 4) = v129;
  v133 = v150;
  if ( v129 >= 0 && v150 <= 0x7FFFFFFF && v153 == 0 )
    v133 = v129 + v150;
  v134 = v133;
  if ( a6 - 1 < (unsigned __int64)v133 )
    v134 = a6 - 1;
  v135 = &v124[v134];
  v136 = 0;
  if ( v125 == v135 )
  {
LABEL_301:
    v137 = v163;
  }
  else
  {
    while ( 1 )
    {
      v137 = v163;
      if ( v163 == 0 )
        break;
      LODWORD(v138) = 0;
      v139 = 0;
      do
      {
        v140 = (unsigned int)v138 + 1000000000LL * (unsigned int)v164[v139];
        v164[v139] = v140;
        v138 = HIDWORD(v140);
        v139 = (unsigned int)(v139 + 1);
      }
      while ( (_DWORD)v139 != v137 );
      if ( HIDWORD(v140) != 0 )
      {
        if ( v163 >= 0x73 )
          v163 = 0;
        else
          v164[v163++] = HIDWORD(v140);
      }
      v141 = sub_14002D9D0(&v163, &v165, v138);
      for ( k = 8; k != -1; --k )
      {
        v143 = v141 % 0xA + 48;
        v141 /= 0xAu;
        if ( (int)v135 - (int)v125 > k )
        {
          v125[k] = v143;
        }
        else if ( v143 != 48 )
        {
          v136 = 1;
        }
      }
      v144 = v135 - v125;
      if ( v135 - v125 > 9 )
        v144 = 9;
      v125 += v144;
      if ( v125 == v135 )
        goto LABEL_301;
    }
  }
  *v125 = 0;
  if ( v137 != 0 || v136 != 0 )
    v9 = 0;
  v153 = 0;
  sub_140030780(&v153, v155, v156);
LABEL_306:
  if ( (_BYTE)v159 != 0 )
    sub_140030810(v158);
  return v9;
}


// === sub_14000DCE0 @ 0x14000dce0 (size=0x10d7) ===
void __fastcall sub_14000DCE0()
{
  __int64 v1; // rax

  if ( qword_1400577D0 == 0 )
  {
    v1 = sub_142E94CEF(&unk_14004CAD0, 13, 0x76A6F6D48540EE2CLL, &unk_14004CA90, 13, 0x151D43953A43B352LL);
    if ( v1 != 0 )
      qword_1400577D0 = __ROL8__(v1 ^ 0x8E2FA37FF7B69732uLL, 50) - 0x71D05C80084968CELL;
  }
  sub_142E56A73();
  __asm { jmp     rbx }
}


// === sub_140011F36 @ 0x140011f36 (size=0xd89) ===
void __fastcall sub_140011F36(__int64 a1, __int64 a2, __int64 a3, __int64 a4, int a5, int a6, char a7, char a8)
{
  __m128i v8; // xmm4
  unsigned __int64 v10; // rax
  __int64 v11; // rdx
  __m128i v12; // xmm3
  __m128i v14; // xmm2
  __int64 v15; // rdx
  bool v17; // r8
  unsigned __int64 v18; // rdx
  __m128d v19; // xmm2
  unsigned int v20; // r10d
  __m128 v21; // xmm2
  __int64 v22; // r9
  __m128 v23; // xmm2
  unsigned int v24; // r8d
  __int64 v25; // rcx
  __int64 v26; // xmm3_8

  __asm { smsw    rcx }
  v10 = _mm_sub_epi64(
          (__m128i)_mm_xor_ps(
                     _mm_xor_ps(
                       (__m128)_mm_shufflehi_epi16((__m128i)(unsigned __int64)&unk_140048360, 45),
                       (__m128)(unsigned __int64)&unk_140048360),
                     (__m128)(unsigned __int64)&unk_140048360),
          (__m128i)0x35933uLL).m128i_u64[0];
  v11 = (unsigned int)_mm_movemask_pd((__m128d)_mm_srli_si128(_mm_srli_si128(v8, 8), 2));
  v12 = (__m128i)((_RCX >> 31) | (v11 - (_bittest64(&v11, (unsigned __int8)v10) + (_RCX >> 31))));
  _RCX = _mm_xor_si128(_mm_sub_epi8(v12, v12), v12).m128i_u64[0] >> 63;
  v14 = _mm_unpackhi_epi16(_mm_shufflelo_epi16((__m128i)_RCX, 16), (__m128i)_RCX);
  v15 = (unsigned int)_mm_movemask_pd((__m128d)_RCX);
  LODWORD(_R9) = _mm_movemask_epi8(v14);
  v17 = (__int16)_R9 >= (__int16)v15;
  _R9 = (unsigned int)_R9;
  LOWORD(_R9) = _R9 - v15;
  LOBYTE(v15) = v17;
  v18 = v15 - ((_R9 < 8) + _RCX);
  v19 = (__m128d)_mm_slli_epi16(v14, 0x10u);
  v20 = _mm_movemask_pd(v19);
  LOBYTE(_RCX) = 1;
  LOWORD(_R9) = 1;
  __asm { rcr     r9w, cl }
  v21 = (__m128)_mm_srli_epi64((__m128i)v19, 8u);
  v22 = (v20 - (__CFSHR__(v17, 8) + v18)) & ((unsigned int)_mm_movemask_pd((__m128d)v21) ^ 0x1400122EBLL);
  v23 = _mm_andnot_ps(v21, v21);
  v24 = _mm_movemask_ps(v23);
  v25 = v24;
  if ( (char)_mm_movemask_epi8((__m128i)v23) >= (char)v24 )
    v25 = v22;
  v26 = _mm_shufflehi_epi16(_mm_andnot_si128((__m128i)v10, (__m128i)v18), 64).m128i_i64[0];
  __asm { jmp     rax }
}


// === BE_MD5_Transform @ 0x140001020 (size=0x8fb) ===
__int64 __fastcall BE_MD5_Transform(_DWORD *a1, int *a2)
{
  int v2; // r8d
  int v3; // r11d
  int v4; // r10d
  int v5; // r9d
  __int128 v6; // xmm1
  __int128 v7; // xmm0
  __int128 v8; // xmm1
  int *v9; // rsi
  int v10; // edx
  int v11; // r8d
  int v12; // r9d
  int v13; // r10d
  int v14; // r11d
  int v15; // edx
  int v16; // r15d
  int v17; // r12d
  int v18; // r14d
  int v19; // r8d
  int v20; // r9d
  int v21; // r10d
  int v22; // edx
  int v23; // edi
  int v24; // r9d
  int v25; // r13d
  int v26; // ebp
  int v27; // r11d
  int v28; // r10d
  int v29; // r11d
  int v30; // ecx
  int v31; // edi
  int v32; // ebx
  int v33; // r10d
  int v34; // r9d
  int v35; // r11d
  int v36; // r8d
  int v37; // edx
  int v38; // r10d
  int v39; // esi
  int v40; // r10d
  int v41; // r9d
  int v42; // r11d
  int v43; // r8d
  int v44; // edx
  int v45; // r10d
  int v46; // r9d
  int v47; // r11d
  int v48; // ebx
  int v49; // edx
  int v50; // r8d
  int v51; // r9d
  int v52; // r10d
  int v53; // edx
  int v54; // r8d
  int v55; // r9d
  int v56; // r10d
  int v57; // r11d
  int v58; // edx
  int v59; // r8d
  int v60; // r9d
  int v61; // r10d
  int v62; // r11d
  int v63; // r8d
  int v64; // edx
  int v65; // r9d
  int v66; // ecx
  int v67; // r10d
  int v68; // r8d
  int v69; // edx
  int v70; // r9d
  int v71; // ecx
  int v72; // r10d
  int v73; // r8d
  int v74; // edx
  int v75; // r9d
  int v76; // ecx
  int v77; // r10d
  int v78; // r11d
  int v79; // r9d
  int v80; // ebx
  int v81; // r8d
  int v82; // edx
  int v83; // ecx
  __int64 result; // rax
  int v85; // [rsp+0h] [rbp-C8h]
  int v86; // [rsp+4h] [rbp-C4h]
  int v87; // [rsp+8h] [rbp-C0h]
  int v88; // [rsp+Ch] [rbp-BCh]
  int v89; // [rsp+10h] [rbp-B8h]
  int v90; // [rsp+14h] [rbp-B4h]
  int v91; // [rsp+18h] [rbp-B0h]
  int v92; // [rsp+1Ch] [rbp-ACh]
  int v93; // [rsp+20h] [rbp-A8h]
  int v94; // [rsp+28h] [rbp-A0h]
  _OWORD v96[4]; // [rsp+40h] [rbp-88h] BYREF

  v2 = a1[2];
  v3 = a1[3];
  v4 = a1[4];
  v5 = a1[5];
  v94 = v2;
  if ( ((unsigned __int8)a2 & 3) != 0 )
  {
    v6 = *((_OWORD *)a2 + 1);
    v96[0] = *(_OWORD *)a2;
    v7 = *((_OWORD *)a2 + 2);
    v96[1] = v6;
    v8 = *((_OWORD *)a2 + 3);
    v96[2] = v7;
    v96[3] = v8;
  }
  v9 = (int *)v96;
  if ( ((unsigned __int8)a2 & 3) == 0 )
    v9 = a2;
  v90 = *v9;
  v10 = v3 + __ROL4__(*v9 + (v3 & v4 | v5 & ~v3) + v2 - 680876936, 7);
  v91 = v9[1];
  v87 = v9[2];
  v11 = v10 + __ROL4__(v91 + (v10 & v3 | v4 & ~v10) + v5 - 389564586, 12);
  v85 = v9[3];
  v12 = v11 + __ROR4__(v87 + (v10 & v11 | v3 & ~v11) + v4 + 606105819, 15);
  v86 = v9[4];
  v13 = v12 + __ROR4__(v85 + (v12 & v11 | v10 & ~v12) + v3 - 1044525330, 10);
  v14 = v13 + __ROL4__(v86 + (v13 & v12 | v11 & ~v13) + v10 - 176418897, 7);
  v15 = v14 + __ROL4__(v9[5] + (v14 & v13 | v12 & ~v14) + v11 + 1200080426, 12);
  v16 = v9[7];
  v17 = v9[10];
  v18 = v9[12];
  v92 = v9[6];
  v19 = v15 + __ROR4__(v92 + (v14 & v15 | v13 & ~v15) + v12 - 1473231341, 15);
  v89 = v9[8];
  v20 = v19 + __ROR4__(v16 + (v19 & v15 | v14 & ~v19) + v13 - 45705983, 10);
  v21 = v20 + __ROL4__(v89 + (v20 & v19 | v15 & ~v20) + v14 + 1770035416, 7);
  v88 = v9[9];
  v93 = v9[11];
  v22 = v21 + __ROL4__(v88 + (v21 & v20 | v19 & ~v21) - 1958414417 + v15, 12);
  v23 = v22 + __ROR4__(v17 + (v21 & v22 | v20 & ~v22) + v19 - 42063, 15);
  v24 = v23 + __ROR4__(v93 - 1990404162 + (v23 & v22 | v21 & ~v23) + v20, 10);
  v25 = v9[13];
  v26 = v9[14];
  v27 = v21 + 1804603682;
  v28 = v23 - 1502002290;
  v29 = v24 + __ROL4__(v18 + (v24 & v23 | v22 & ~v24) + v27, 7);
  v30 = v23 & ~v29;
  v31 = v9[15];
  v32 = v29 + __ROL4__(v25 + (v29 & v24 | v30) + v22 - 40341101, 12);
  v33 = v32 + __ROR4__(v26 + (v29 & v32 | v24 & ~v32) + v28, 15);
  v34 = v33 + __ROR4__(v31 + (v33 & v32 | v29 & ~v33) + 1236535329 + v24, 10);
  v35 = v34 + __ROL4__(v91 - 165796510 + (v34 & v32 | v33 & ~v32) + v29, 5);
  v36 = v35 + __ROL4__(v32 + v92 - 1069501632 + (v34 & ~v33 | v35 & v33), 9);
  v37 = v36 + __ROL4__(v93 + (v34 & v36 | v35 & ~v34) + v33 + 643717713, 14);
  v38 = *v9 + (v35 & v37 | v36 & ~v35) + v34 - 373897302;
  v39 = v9[5];
  v40 = v37 + __ROR4__(v38, 12);
  v41 = v40 + __ROL4__(v39 + (v40 & v36 | v37 & ~v36) + v35 - 701558691, 5);
  v42 = v41 + __ROL4__(v17 + (v41 & v37 | v40 & ~v37) + v36 + 38016083, 9);
  v43 = v42 + __ROL4__(v31 + (v40 & v42 | v41 & ~v40) + v37 - 660478335, 14);
  v44 = v43 + __ROR4__(v86 + (v41 & v43 | v42 & ~v41) + v40 - 405537848, 12);
  v45 = v44 + __ROL4__(v88 + (v44 & v42 | v43 & ~v42) + v41 + 568446438, 5);
  v46 = v45 + __ROL4__(v26 + (v45 & v43 | v44 & ~v43) + v42 - 1019803690, 9);
  v47 = v46 + __ROL4__(v43 + v85 + (v44 & v46 | v45 & ~v44) - 187363961, 14);
  v48 = v47 + __ROR4__(v89 + (v45 & v47 | v46 & ~v45) + v44 + 1163531501, 12);
  v49 = v48 + __ROL4__(v25 + (v48 & v46 | v47 & ~v46) + v45 - 1444681467, 5);
  v50 = v49 + __ROL4__(v87 + (v49 & v47 | v48 & ~v47) + v46 - 51403784, 9);
  v51 = v50 + __ROL4__(v16 + (v48 & v50 | v49 & ~v48) + v47 + 1735328473, 14);
  v52 = v51 + __ROR4__(v48 + v18 + (v49 & v51 | v50 & ~v49) - 1926607734, 12);
  v53 = v52 + __ROL4__(v39 + (v52 ^ v51 ^ v50) - 378558 + v49, 4);
  v54 = v53 + __ROL4__(v89 + (v53 ^ v52 ^ v51) - 2022574463 + v50, 11);
  v55 = v54 + __ROL4__(v93 + (v53 ^ v52 ^ v54) + 1839030562 + v51, 16);
  v56 = v55 + __ROR4__(v26 + (v53 ^ v55 ^ v54) - 35309556 + v52, 9);
  v57 = v56 + __ROL4__(v91 + (v56 ^ v55 ^ v54) + v53 - 1530992060, 4);
  v58 = v57 + __ROL4__(v86 + (v57 ^ v56 ^ v55) + v54 + 1272893353, 11);
  v59 = v58 + __ROL4__(v16 + (v57 ^ v56 ^ v58) + v55 - 155497632, 16);
  v60 = v59 + __ROR4__(v17 + (v57 ^ v59 ^ v58) + v56 - 1094730640, 9);
  v61 = v60 + __ROL4__(v25 + (v60 ^ v59 ^ v58) + v57 + 681279174, 4);
  v62 = v61 + __ROL4__(v90 + (v61 ^ v60 ^ v59) + v58 - 358537222, 11);
  v63 = v62 + __ROL4__(v85 + (v61 ^ v60 ^ v62) - 722521979 + v59, 16);
  v64 = v63 + __ROR4__(v92 + (v61 ^ v63 ^ v62) + v60 + 76029189, 9);
  v65 = v64 + __ROL4__(v88 + (v64 ^ v63 ^ v62) + v61 - 640364487, 4);
  v66 = v65 + __ROL4__(v62 + v18 + (v65 ^ v64 ^ v63) - 421815835, 11);
  v67 = v66 + __ROL4__(v31 + (v65 ^ v64 ^ v66) + v63 + 530742520, 16);
  v68 = v67 + __ROR4__(v87 + (v65 ^ v67 ^ v66) + v64 - 995338651, 9);
  v69 = v68 + __ROL4__(v90 + (v67 ^ (v68 | ~v66)) + v65 - 198630844, 6);
  v70 = v69 + __ROL4__(v16 + (v68 ^ (v69 | ~v67)) + v66 + 1126891415, 10);
  v71 = v70 + __ROL4__(v26 + (v69 ^ (v70 | ~v68)) + v67 - 1416354905, 15);
  v72 = v71 + __ROR4__(v39 + (v70 ^ (v71 | ~v69)) + v68 - 57434055, 11);
  v73 = v72 + __ROL4__(v18 + (v71 ^ (v72 | ~v70)) + v69 + 1700485571, 6);
  v74 = v73 + __ROL4__(v85 + (v72 ^ (v73 | ~v71)) + v70 - 1894986606, 10);
  v75 = v74 + __ROL4__(v17 + (v73 ^ (v74 | ~v72)) + v71 - 1051523, 15);
  v76 = v75 + __ROR4__(v91 + (v74 ^ (v75 | ~v73)) + v72 - 2054922799, 11);
  v77 = v76 + __ROL4__(v89 + (v75 ^ (v76 | ~v74)) + v73 + 1873313359, 6);
  v78 = v77 + __ROL4__(v31 + (v76 ^ (v77 | ~v75)) + v74 - 30611744, 10);
  v79 = v78 + __ROL4__(v92 + (v77 ^ (v78 | ~v76)) - 1560198380 + v75, 15);
  v80 = v79 + __ROR4__(v25 + (v78 ^ (v79 | ~v77)) + v76 + 1309151649, 11);
  v81 = v80 + __ROL4__(v77 + v86 + (v79 ^ (v80 | ~v78)) - 145523070, 6);
  v82 = v81 + __ROL4__(v78 + v93 + (v80 ^ (v81 | ~v79)) - 1120210379, 10);
  v83 = v82 + __ROL4__(v87 + (v81 ^ (v82 | ~v80)) + v79 + 718787259, 15);
  a1[2] = v81 + v94;
  a1[4] += v83;
  result = (unsigned int)(v83 + a1[3] + __ROR4__(v88 + (v82 ^ (v83 | ~v81)) + v80 - 343485551, 11));
  a1[5] += v82;
  a1[3] = result;
  return result;
}


// === sub_14001DD74 @ 0x14001dd74 (size=0x76a) ===
__int64 __fastcall sub_14001DD74(__int64 a1, __int16 **a2, __int64 a3, __int64 a4)
{
  __int16 *v4; // r15
  unsigned int v5; // r14d
  __int16 *v7; // rcx
  unsigned __int16 v8; // bx
  unsigned int v9; // ebp
  char v10; // si
  int v11; // ecx
  int v12; // eax
  int v13; // ecx
  unsigned int v14; // eax
  __int16 *v15; // rcx
  __int16 v16; // dx
  __int16 *v17; // r8
  int v18; // eax
  int v19; // eax
  __int64 v20; // rdx
  __int64 v21; // r9
  __int64 v22; // rcx
  int v23; // eax
  int v24; // ecx
  __int16 *v25; // r8
  bool v26; // cl
  bool v27; // cf
  bool v28; // zf
  __int16 *v29; // rax
  __int64 result; // rax
  __int16 *v31; // rdx
  __int16 *v32; // rdx
  __int16 *v33; // [rsp+90h] [rbp-48h]

  v4 = *a2;
  v33 = *a2;
  v5 = a3;
  if ( *a2 == nullptr )
  {
    *(_DWORD *)sub_140023A60(a1, a2, a3, a4) = 22;
    sub_1400238B8();
    goto LABEL_6;
  }
  if ( (_DWORD)a3 != 0 && (unsigned int)(a3 - 2) > 0x22 )
  {
    *(_BYTE *)(a1 + 48) = 1;
    *(_DWORD *)(a1 + 44) = 22;
    sub_140023800(0, 0, 0, 0, 0, a1);
LABEL_6:
    v7 = a2[1];
    if ( v7 != nullptr )
      *(_QWORD *)v7 = *a2;
    return 0;
  }
  v8 = *v4;
  v9 = 0;
  *a2 = v4 + 1;
  v10 = a4 | 2;
  if ( v8 != 45 )
    v10 = a4;
  if ( ((v8 - 43) & 0xFFFD) == 0 )
  {
    v8 = v4[1];
    *a2 = v4 + 2;
  }
  v11 = 48;
  if ( (a3 & 0xFFFFFFEF) != 0 )
    goto LABEL_75;
  if ( v8 >= 0x30u )
  {
    if ( v8 < 0x3Au )
    {
LABEL_15:
      v12 = v8 - v11;
      goto LABEL_56;
    }
    if ( v8 >= 0xFF10u )
    {
      if ( v8 < 0xFF1Au )
      {
        v12 = v8 - 65296;
LABEL_56:
        if ( v12 != -1 )
          goto LABEL_62;
      }
    }
    else if ( v8 >= 0x660u )
    {
      if ( v8 < 0x66Au )
      {
        v12 = v8 - 1632;
        goto LABEL_56;
      }
      if ( v8 >= 0x6F0u )
      {
        if ( v8 < 0x6FAu )
        {
          v12 = v8 - 1776;
          goto LABEL_56;
        }
        if ( v8 >= 0x966u )
        {
          if ( v8 < 0x970u )
          {
            v12 = v8 - 2406;
            goto LABEL_56;
          }
          if ( v8 >= 0x9E6u )
          {
            if ( v8 < 0x9F0u )
            {
              v12 = v8 - 2534;
              goto LABEL_56;
            }
            if ( v8 >= 0xA66u )
            {
              if ( v8 < 0xA70u )
              {
                v12 = v8 - 2662;
                goto LABEL_56;
              }
              v11 = 2790;
              if ( v8 >= 0xAE6u )
              {
                if ( v8 < 0xAF0u )
                  goto LABEL_15;
                v11 = 2918;
                if ( v8 >= 0xB66u )
                {
                  if ( v8 < 0xB70u )
                    goto LABEL_15;
                  v11 = 3174;
                  if ( v8 >= 0xC66u )
                  {
                    if ( v8 < 0xC70u )
                      goto LABEL_15;
                    v11 = 3302;
                    if ( v8 >= 0xCE6u )
                    {
                      if ( v8 < 0xCF0u )
                        goto LABEL_15;
                      v11 = 3430;
                      if ( v8 >= 0xD66u )
                      {
                        if ( v8 < 0xD70u )
                          goto LABEL_15;
                        v11 = 3664;
                        if ( v8 >= 0xE50u )
                        {
                          if ( v8 < 0xE5Au )
                            goto LABEL_15;
                          v11 = 3792;
                          if ( v8 >= 0xED0u )
                          {
                            if ( v8 < 0xEDAu )
                              goto LABEL_15;
                            v11 = 3872;
                            if ( v8 >= 0xF20u )
                            {
                              if ( v8 < 0xF2Au )
                                goto LABEL_15;
                              v11 = 4160;
                              if ( v8 >= 0x1040u )
                              {
                                if ( v8 < 0x104Au )
                                  goto LABEL_15;
                                v11 = 6112;
                                if ( v8 >= 0x17E0u )
                                {
                                  if ( v8 < 0x17EAu )
                                    goto LABEL_15;
                                  v11 = 6160;
                                  if ( (unsigned __int16)(v8 - 6160) <= 9u )
                                    goto LABEL_15;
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
  v13 = v8;
  v14 = v8 - 97;
  if ( (unsigned int)v8 - 65 > 0x19 && v14 > 0x19 )
    goto LABEL_71;
  if ( v14 <= 0x19 )
    v13 = v8 - 32;
  v12 = v13 - 55;
LABEL_62:
  if ( v12 != 0 )
  {
LABEL_71:
    v19 = 10;
    goto LABEL_72;
  }
  v15 = *a2;
  v16 = **a2;
  v17 = *a2 + 1;
  *a2 = v17;
  if ( ((v16 - 88) & 0xFFDF) == 0 )
  {
    v8 = *v17;
    *a2 = v17 + 1;
    v19 = 16;
LABEL_72:
    if ( v5 != 0 )
      v19 = v5;
    v5 = v19;
    goto LABEL_75;
  }
  *a2 = v15;
  v18 = 8;
  if ( v5 != 0 )
    v18 = v5;
  v5 = v18;
  if ( v16 != 0 && *v15 != v16 )
  {
    *(_DWORD *)((__int64 (*)(void))sub_140023A60)() = 22;
    sub_1400238B8();
  }
LABEL_75:
  v20 = 0xFFFFFFFF % v5;
  v21 = 0xFFFFFFFF / v5;
  while ( 1 )
  {
    if ( v8 >= 0x30u )
    {
      if ( v8 < 0x3Au )
      {
        v22 = (unsigned int)v8 - 48;
        goto LABEL_117;
      }
      if ( v8 >= 0xFF10u )
      {
        if ( v8 < 0xFF1Au )
        {
          v22 = (unsigned int)v8 - 65296;
LABEL_117:
          if ( (_DWORD)v22 != -1 )
            goto LABEL_126;
        }
      }
      else if ( v8 >= 0x660u )
      {
        if ( v8 < 0x66Au )
        {
          v22 = (unsigned int)v8 - 1632;
          goto LABEL_117;
        }
        if ( v8 >= 0x6F0u )
        {
          if ( v8 < 0x6FAu )
          {
            v22 = (unsigned int)v8 - 1776;
            goto LABEL_117;
          }
          v23 = 2406;
          if ( v8 >= 0x966u )
          {
            if ( v8 < 0x970u )
              goto LABEL_88;
            v23 = 2534;
            if ( v8 >= 0x9E6u )
            {
              if ( v8 < 0x9F0u )
                goto LABEL_88;
              v23 = 2662;
              if ( v8 >= 0xA66u )
              {
                if ( v8 < 0xA70u )
                  goto LABEL_88;
                v23 = 2790;
                if ( v8 >= 0xAE6u )
                {
                  if ( v8 < 0xAF0u )
                    goto LABEL_88;
                  v23 = 2918;
                  if ( v8 >= 0xB66u )
                  {
                    if ( v8 < 0xB70u )
                      goto LABEL_88;
                    v23 = 3174;
                    if ( v8 >= 0xC66u )
                    {
                      if ( v8 < 0xC70u )
                        goto LABEL_88;
                      v23 = 3302;
                      if ( v8 >= 0xCE6u )
                      {
                        if ( v8 < 0xCF0u )
                          goto LABEL_88;
                        v23 = 3430;
                        if ( v8 >= 0xD66u )
                        {
                          if ( v8 < 0xD70u )
                            goto LABEL_88;
                          v23 = 3664;
                          if ( v8 >= 0xE50u )
                          {
                            if ( v8 < 0xE5Au )
                              goto LABEL_88;
                            v23 = 3792;
                            if ( v8 >= 0xED0u )
                            {
                              if ( v8 < 0xEDAu )
                                goto LABEL_88;
                              v23 = 3872;
                              if ( v8 >= 0xF20u )
                              {
                                if ( v8 < 0xF2Au )
                                  goto LABEL_88;
                                v23 = 4160;
                                if ( v8 >= 0x1040u )
                                {
                                  if ( v8 < 0x104Au )
                                    goto LABEL_88;
                                  v23 = 6112;
                                  if ( v8 >= 0x17E0u )
                                  {
                                    if ( v8 < 0x17EAu )
                                    {
LABEL_88:
                                      v22 = (unsigned int)v8 - v23;
                                      goto LABEL_117;
                                    }
                                    v20 = 6160;
                                    if ( (unsigned __int16)(v8 - 6160) <= 9u )
                                    {
                                      v22 = (unsigned int)v8 - 6160;
                                      goto LABEL_117;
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
    if ( ((v24 = v8, v8 < 0x41u) || v8 > 0x5Au) && (v8 < 0x61u || v8 > 0x7Au) )
    {
      v22 = 0xFFFFFFFFLL;
    }
    else
    {
      if ( (unsigned __int16)(v8 - 97) <= 0x19u )
        v24 = v8 - 32;
      v22 = (unsigned int)(v24 - 55);
    }
LABEL_126:
    v25 = *a2;
    if ( (unsigned int)v22 >= v5 )
      break;
    v8 = *v25;
    v20 = v5 * v9 + (unsigned int)v22;
    v26 = (unsigned int)v20 < v5 * v9;
    v27 = v9 < (unsigned int)v21;
    v28 = v9 == (_DWORD)v21;
    v9 = v20;
    *a2 = v25 + 1;
    v10 |= (4 * (!v27 && !v28 || v26)) | 8;
  }
  *a2 = v25 - 1;
  if ( v8 != 0 && *(v25 - 1) != v8 )
  {
    *(_DWORD *)sub_140023A60(v22, v20, v25, v21) = 22;
    sub_1400238B8();
  }
  if ( (v10 & 8) != 0 )
  {
    result = 0x7FFFFFFF;
    if ( (v10 & 4) != 0 )
      goto LABEL_139;
    if ( (v10 & 1) != 0 )
    {
      if ( (v10 & 2) == 0 )
      {
        if ( v9 <= 0x7FFFFFFF )
          goto LABEL_141;
        goto LABEL_139;
      }
      if ( v9 > 0x80000000 )
      {
LABEL_139:
        *(_BYTE *)(a1 + 48) = 1;
        *(_DWORD *)(a1 + 44) = 34;
        if ( (v10 & 1) != 0 )
        {
          v32 = a2[1];
          if ( (v10 & 2) != 0 )
          {
            if ( v32 != nullptr )
              *(_QWORD *)v32 = *a2;
            return 0x80000000LL;
          }
          else if ( v32 != nullptr )
          {
            *(_QWORD *)v32 = *a2;
          }
          return result;
        }
        v9 = 0xFFFFFFFF;
LABEL_141:
        v31 = a2[1];
        if ( v31 != nullptr )
          *(_QWORD *)v31 = *a2;
        return v9;
      }
    }
    else if ( (v10 & 2) == 0 )
    {
      goto LABEL_141;
    }
    v9 = -v9;
    goto LABEL_141;
  }
  v29 = a2[1];
  *a2 = v33;
  if ( v29 != nullptr )
    *(_QWORD *)v29 = v33;
  return 0;
}


// === sub_14001C220 @ 0x14001c220 (size=0x675) ===
__int64 __fastcall sub_14001C220(unsigned __int64 a1, unsigned __int64 a2, unsigned __int64 a3, __int64 a4)
{
  __int64 result; // rax
  int v5; // ecx
  __int16 v6; // r9
  char v7; // r10
  __int16 v8; // cx
  char v9; // r9
  __int16 v10; // r8
  char v11; // r9
  int v12; // ecx
  __int16 v13; // r9
  char v14; // r8
  int v15; // ecx
  char v16; // r9
  __int16 v17; // cx
  char v18; // cl
  int v19; // ecx
  __int16 v20; // r8
  char v21; // r8
  __m128i v22; // xmm2
  __int64 v23; // r9
  unsigned __int64 v24; // r9
  unsigned __int64 v25; // r9
  __m128i v26; // xmm0
  __m128i v27; // xmm5
  __int64 v28; // r9
  __m128i v29; // xmm2
  __m128i v30; // xmm3
  __m128i v31; // xmm4
  __m128i v32; // xmm2
  __m128i v33; // xmm3
  __m128i v34; // xmm4
  unsigned __int64 v35; // r9
  char *v36; // r11
  _OWORD *v37; // r10
  __int64 v38; // rdx
  unsigned __int64 v39; // rcx
  __int128 v40; // xmm0
  unsigned __int64 v41; // rcx
  unsigned __int64 v42; // r8
  _OWORD *v43; // rax
  __int128 v44; // xmm1
  unsigned __int64 v45; // r9
  __int128 v46; // xmm0
  __int128 v47; // xmm1
  __int128 v48; // xmm1
  __int128 v49; // xmm1
  __int128 v50; // xmm0
  __int128 v51; // xmm1
  unsigned __int64 i; // r9
  __m256i v53; // 0:ymm0.32
  __m256i v54; // 0:ymm2.32
  __m256i v55; // 0:ymm2.32
  __m256i v56; // 0:ymm2.32
  __m256i v57; // 0:ymm2.32
  __m256i v58; // 0:ymm3.32
  __m256i v59; // 0:ymm3.32
  __m256i v60; // 0:ymm3.32
  __m256i v61; // 0:ymm3.32
  __m256i v62; // 0:ymm4.32
  __m256i v63; // 0:ymm4.32
  __m256i v64; // 0:ymm4.32
  __m256i v65; // 0:ymm4.32
  __m256i v66; // 0:ymm5.32

  result = a1;
  switch ( a3 )
  {
    case 0uLL:
      return result;
    case 1uLL:
      *(_BYTE *)a1 = *(_BYTE *)a2;
      return result;
    case 2uLL:
      *(_WORD *)a1 = *(_WORD *)a2;
      return result;
    case 3uLL:
      v14 = *(_BYTE *)(a2 + 2);
      *(_WORD *)a1 = *(_WORD *)a2;
      *(_BYTE *)(a1 + 2) = v14;
      return result;
    case 4uLL:
      *(_DWORD *)a1 = *(_DWORD *)a2;
      return result;
    case 5uLL:
      v21 = *(_BYTE *)(a2 + 4);
      *(_DWORD *)a1 = *(_DWORD *)a2;
      *(_BYTE *)(a1 + 4) = v21;
      return result;
    case 6uLL:
      v20 = *(_WORD *)(a2 + 4);
      *(_DWORD *)a1 = *(_DWORD *)a2;
      *(_WORD *)(a1 + 4) = v20;
      return result;
    case 7uLL:
      v10 = *(_WORD *)(a2 + 4);
      v11 = *(_BYTE *)(a2 + 6);
      *(_DWORD *)a1 = *(_DWORD *)a2;
      *(_WORD *)(a1 + 4) = v10;
      *(_BYTE *)(a1 + 6) = v11;
      return result;
    case 8uLL:
      *(_QWORD *)a1 = *(_QWORD *)a2;
      return result;
    case 9uLL:
      v18 = *(_BYTE *)(a2 + 8);
      *(_QWORD *)result = *(_QWORD *)a2;
      *(_BYTE *)(result + 8) = v18;
      return result;
    case 0xAuLL:
      v17 = *(_WORD *)(a2 + 8);
      *(_QWORD *)result = *(_QWORD *)a2;
      *(_WORD *)(result + 8) = v17;
      return result;
    case 0xBuLL:
      v8 = *(_WORD *)(a2 + 8);
      v9 = *(_BYTE *)(a2 + 10);
      *(_QWORD *)result = *(_QWORD *)a2;
      *(_WORD *)(result + 8) = v8;
      *(_BYTE *)(result + 10) = v9;
      return result;
    case 0xCuLL:
      v19 = *(_DWORD *)(a2 + 8);
      *(_QWORD *)result = *(_QWORD *)a2;
      *(_DWORD *)(result + 8) = v19;
      return result;
    case 0xDuLL:
      v15 = *(_DWORD *)(a2 + 8);
      v16 = *(_BYTE *)(a2 + 12);
      *(_QWORD *)result = *(_QWORD *)a2;
      *(_DWORD *)(result + 8) = v15;
      *(_BYTE *)(result + 12) = v16;
      return result;
    case 0xEuLL:
      v12 = *(_DWORD *)(a2 + 8);
      v13 = *(_WORD *)(a2 + 12);
      *(_QWORD *)result = *(_QWORD *)a2;
      *(_DWORD *)(result + 8) = v12;
      *(_WORD *)(result + 12) = v13;
      return result;
    case 0xFuLL:
      v5 = *(_DWORD *)(a2 + 8);
      v6 = *(_WORD *)(a2 + 12);
      v7 = *(_BYTE *)(a2 + 14);
      *(_QWORD *)result = *(_QWORD *)a2;
      *(_DWORD *)(result + 8) = v5;
      *(_WORD *)(result + 12) = v6;
      *(_BYTE *)(result + 14) = v7;
      return result;
    default:
      if ( a3 <= 0x20 )
      {
        v22 = *(__m128i *)(a2 + a3 - 16);
        *(__m128i *)a1 = *(__m128i *)a2;
        *(__m128i *)(a1 + a3 - 16) = v22;
        return result;
      }
      if ( a2 < a1 )
      {
        a4 = a2 + a3;
        if ( a1 < a2 + a3 )
        {
          v36 = (char *)a1;
          v37 = (_OWORD *)a2;
          v38 = a2 - a1;
          v39 = a3 + a1;
          v40 = *(_OWORD *)(v39 + v38 - 16);
          v41 = v39 - 16;
          v42 = a3 - 16;
          if ( (v41 & 0xF) != 0 )
          {
            v43 = (_OWORD *)v41;
            v41 &= 0xFFFFFFFFFFFFFFF0uLL;
            v44 = v40;
            v40 = *(_OWORD *)(v41 + v38);
            *v43 = v44;
            v42 = v41 - (_QWORD)v36;
          }
          v45 = v42 >> 7;
          if ( v42 >> 7 != 0 )
          {
            for ( *(_OWORD *)v41 = v40; ; *(_OWORD *)v41 = v51 )
            {
              v46 = *(_OWORD *)(v41 + v38 - 16);
              v47 = *(_OWORD *)(v41 + v38 - 32);
              v41 -= 128LL;
              *(_OWORD *)(v41 + 112) = v46;
              *(_OWORD *)(v41 + 96) = v47;
              v48 = *(_OWORD *)(v41 + v38 + 64);
              --v45;
              *(_OWORD *)(v41 + 80) = *(_OWORD *)(v41 + v38 + 80);
              *(_OWORD *)(v41 + 64) = v48;
              v49 = *(_OWORD *)(v41 + v38 + 32);
              *(_OWORD *)(v41 + 48) = *(_OWORD *)(v41 + v38 + 48);
              *(_OWORD *)(v41 + 32) = v49;
              v50 = *(_OWORD *)(v41 + v38 + 16);
              v51 = *(_OWORD *)(v41 + v38);
              if ( v45 == 0 )
                break;
              *(_OWORD *)(v41 + 16) = v50;
            }
            *(_OWORD *)(v41 + 16) = v50;
            v42 &= 0x7Fu;
            v40 = v51;
          }
          for ( i = v42 >> 4; i != 0; --i )
          {
            *(_OWORD *)v41 = v40;
            v41 -= 16LL;
            v40 = *(_OWORD *)(v41 + v38);
          }
          if ( (v42 & 0xF) != 0 )
            *(_OWORD *)v36 = *v37;
          *(_OWORD *)v41 = v40;
          return (__int64)v36;
        }
      }
      if ( (unsigned int)dword_140051018 < 3 )
      {
        if ( a3 <= 0x800 || (dword_140052108 & 2) == 0 )
        {
          v26 = *(__m128i *)a2;
          v27 = *(__m128i *)(a2 + a3 - 16);
          if ( a3 > 0x80 )
          {
            v28 = (a1 & 0xF) - 16;
            a1 -= v28;
            a2 -= v28;
            a3 += v28;
            if ( a3 > 0x80 )
            {
              do
              {
                v29 = *(__m128i *)(a2 + 16);
                v30 = *(__m128i *)(a2 + 32);
                v31 = *(__m128i *)(a2 + 48);
                *(__m128i *)a1 = *(__m128i *)a2;
                *(__m128i *)(a1 + 16) = v29;
                *(__m128i *)(a1 + 32) = v30;
                *(__m128i *)(a1 + 48) = v31;
                v32 = *(__m128i *)(a2 + 80);
                v33 = *(__m128i *)(a2 + 96);
                v34 = *(__m128i *)(a2 + 112);
                *(__m128i *)(a1 + 64) = *(__m128i *)(a2 + 64);
                *(__m128i *)(a1 + 80) = v32;
                *(__m128i *)(a1 + 96) = v33;
                *(__m128i *)(a1 + 112) = v34;
                a1 += 128LL;
                a2 += 128LL;
                a3 -= 128LL;
              }
              while ( a3 >= 0x80 );
            }
          }
          v35 = (a3 + 15) & 0xFFFFFFFFFFFFFFF0uLL;
          switch ( v35 >> 4 )
          {
            case 0uLL:
              goto LABEL_67;
            case 1uLL:
              goto LABEL_66;
            case 2uLL:
              goto LABEL_65;
            case 3uLL:
              goto LABEL_64;
            case 4uLL:
              goto LABEL_63;
            case 5uLL:
              goto LABEL_62;
            case 6uLL:
              goto LABEL_61;
            case 7uLL:
              goto LABEL_60;
            case 8uLL:
              *(__m128i *)(a1 + v35 - 128) = *(__m128i *)(a2 + v35 - 128);
LABEL_60:
              *(__m128i *)(a1 + v35 - 112) = *(__m128i *)(a2 + v35 - 112);
LABEL_61:
              *(__m128i *)(a1 + v35 - 96) = *(__m128i *)(a2 + v35 - 96);
LABEL_62:
              *(__m128i *)(a1 + v35 - 80) = *(__m128i *)(a2 + v35 - 80);
LABEL_63:
              *(__m128i *)(a1 + v35 - 64) = *(__m128i *)(a2 + v35 - 64);
LABEL_64:
              *(__m128i *)(a1 + v35 - 48) = *(__m128i *)(a2 + v35 - 48);
LABEL_65:
              *(__m128i *)(a1 + v35 - 32) = *(__m128i *)(a2 + v35 - 32);
LABEL_66:
              *(__m128i *)(a1 + a3 - 16) = v27;
LABEL_67:
              *(__m128i *)result = v26;
              break;
            default:
              abort();
          }
          return result;
        }
        return sub_14001C200(a1, a2, a3, a4);
      }
      if ( a3 > 0x2000 && a3 <= 0x180000 && (dword_140052108 & 2) != 0 )
        return sub_14001C200(a1, a2, a3, a4);
      v53 = *(__m256i *)a2;
      v66 = *(__m256i *)(a2 + a3 - 32);
      if ( a3 <= 0x100 || (v23 = (a1 & 0x1F) - 32, a1 -= v23, a2 -= v23, a3 += v23, a3 <= 0x100) )
      {
LABEL_29:
        v24 = (a3 + 31) & 0xFFFFFFFFFFFFFFE0uLL;
        switch ( v24 >> 5 )
        {
          case 0uLL:
            goto LABEL_39;
          case 1uLL:
            goto LABEL_38;
          case 2uLL:
            goto LABEL_37;
          case 3uLL:
            goto LABEL_36;
          case 4uLL:
            goto LABEL_35;
          case 5uLL:
            goto LABEL_34;
          case 6uLL:
            goto LABEL_33;
          case 7uLL:
            goto LABEL_32;
          case 8uLL:
            *(__m256i *)(a1 + v24 - 256) = *(__m256i *)(a2 + v24 - 256);
LABEL_32:
            *(__m256i *)(a1 + v24 - 224) = *(__m256i *)(a2 + v24 - 224);
LABEL_33:
            *(__m256i *)(a1 + v24 - 192) = *(__m256i *)(a2 + v24 - 192);
LABEL_34:
            *(__m256i *)(a1 + v24 - 160) = *(__m256i *)(a2 + v24 - 160);
LABEL_35:
            *(__m256i *)(a1 + v24 - 128) = *(__m256i *)(a2 + v24 - 128);
LABEL_36:
            *(__m256i *)(a1 + v24 - 96) = *(__m256i *)(a2 + v24 - 96);
LABEL_37:
            *(__m256i *)(a1 + v24 - 64) = *(__m256i *)(a2 + v24 - 64);
LABEL_38:
            *(__m256i *)(a1 + a3 - 32) = v66;
LABEL_39:
            *(__m256i *)result = v53;
            break;
          default:
            abort();
        }
        return result;
      }
      if ( a3 <= 0x180000 )
      {
        do
        {
          v54 = *(__m256i *)(a2 + 32);
          v58 = *(__m256i *)(a2 + 64);
          v62 = *(__m256i *)(a2 + 96);
          *(__m256i *)a1 = *(__m256i *)a2;
          *(__m256i *)(a1 + 32) = v54;
          *(__m256i *)(a1 + 64) = v58;
          *(__m256i *)(a1 + 96) = v62;
          v55 = *(__m256i *)(a2 + 160);
          v59 = *(__m256i *)(a2 + 192);
          v63 = *(__m256i *)(a2 + 224);
          *(__m256i *)(a1 + 128) = *(__m256i *)(a2 + 128);
          *(__m256i *)(a1 + 160) = v55;
          *(__m256i *)(a1 + 192) = v59;
          *(__m256i *)(a1 + 224) = v63;
          a1 += 256LL;
          a2 += 256LL;
          a3 -= 256LL;
        }
        while ( a3 >= 0x100 );
        goto LABEL_29;
      }
      do
      {
        v56 = *(__m256i *)(a2 + 32);
        v60 = *(__m256i *)(a2 + 64);
        v64 = *(__m256i *)(a2 + 96);
        *(__m256i *)a1 = *(__m256i *)a2;
        *(__m256i *)(a1 + 32) = v56;
        *(__m256i *)(a1 + 64) = v60;
        *(__m256i *)(a1 + 96) = v64;
        v57 = *(__m256i *)(a2 + 160);
        v61 = *(__m256i *)(a2 + 192);
        v65 = *(__m256i *)(a2 + 224);
        *(__m256i *)(a1 + 128) = *(__m256i *)(a2 + 128);
        *(__m256i *)(a1 + 160) = v57;
        *(__m256i *)(a1 + 192) = v61;
        *(__m256i *)(a1 + 224) = v65;
        a1 += 256LL;
        a2 += 256LL;
        a3 -= 256LL;
      }
      while ( a3 >= 0x100 );
      v25 = (a3 + 31) & 0xFFFFFFFFFFFFFFE0uLL;
      switch ( v25 >> 5 )
      {
        case 0uLL:
          goto LABEL_51;
        case 1uLL:
          goto LABEL_50;
        case 2uLL:
          goto LABEL_49;
        case 3uLL:
          goto LABEL_48;
        case 4uLL:
          goto LABEL_47;
        case 5uLL:
          goto LABEL_46;
        case 6uLL:
          goto LABEL_45;
        case 7uLL:
          goto LABEL_44;
        case 8uLL:
          *(__m256i *)(a1 + v25 - 256) = *(__m256i *)(a2 + v25 - 256);
LABEL_44:
          *(__m256i *)(a1 + v25 - 224) = *(__m256i *)(a2 + v25 - 224);
LABEL_45:
          *(__m256i *)(a1 + v25 - 192) = *(__m256i *)(a2 + v25 - 192);
LABEL_46:
          *(__m256i *)(a1 + v25 - 160) = *(__m256i *)(a2 + v25 - 160);
LABEL_47:
          *(__m256i *)(a1 + v25 - 128) = *(__m256i *)(a2 + v25 - 128);
LABEL_48:
          *(__m256i *)(a1 + v25 - 96) = *(__m256i *)(a2 + v25 - 96);
LABEL_49:
          *(__m256i *)(a1 + v25 - 64) = *(__m256i *)(a2 + v25 - 64);
LABEL_50:
          *(__m256i *)(a1 + a3 - 32) = v66;
LABEL_51:
          *(__m256i *)result = v53;
          _mm_sfence();
          break;
        default:
          abort();
      }
      return result;
  }
}


// === sub_1400309B0 @ 0x1400309b0 (size=0x5ab) ===
unsigned __int64 __fastcall sub_1400309B0(__int64 a1, __int64 a2)
{
  __int128 v2; // xmm0
  unsigned __int64 result; // rax
  __m128i v4; // xmm3
  double v5; // xmm6_8
  __m128i v6; // xmm2
  __m128i v7; // xmm2
  double v8; // xmm6_8
  double v9; // xmm4_8
  unsigned __int64 v10; // xmm1_8
  __int128 v11; // xmm2

  if ( dword_140052C3C == 0 )
  {
    result = v2;
    v4 = _mm_sub_epi64(_mm_srli_epi64((__m128i)v2, 0x34u), (__m128i)xmmword_14003AE60);
    if ( COERCE_DOUBLE(v2 & 0x7FF0000000000000LL) == INFINITY )
    {
      if ( (_QWORD)v2 == 0x7FF0000000000000LL )
        return result;
      if ( (_QWORD)v2 != 0xFFF0000000000000uLL )
        return v2 | 0x8000000000000LL;
      return sub_140031D10(a1, a2, 2);
    }
    v5 = _mm_cvtepi32_pd(v4).m128d_f64[0];
    if ( *(double *)&v2 > 0.0 )
    {
      v6 = _mm_and_si128((__m128i)v2, (__m128i)xmmword_14003AE80);
      if ( v5 == -1023.0 )
      {
        v7 = _mm_or_si128(v6, (__m128i)xmmword_14003AF10);
        *(double *)v7.m128i_i64 = *(double *)v7.m128i_i64 - 1.0;
        result = _mm_and_si128(v7, (__m128i)xmmword_14003AE80).m128i_u64[0];
      }
      result = 2 * (result & 0x80000000000LL) + (result & 0xFF00000000000LL);
      if ( fabs(*(double *)&v2 - 1.0) >= 0.0625 )
        result >>= 44;
      return result;
    }
    if ( *(double *)&v2 != 0.0 )
      return sub_140031D10(a1, a2, 2);
    return sub_140031D10(a1, a2, 1);
  }
  result = v2;
  v8 = _mm_cvtepi32_pd(_mm_sub_epi64(_mm_srli_epi64((__m128i)v2, 52), (__m128i)xmmword_14003AE60)).m128d_f64[0];
  if ( COERCE_DOUBLE(v2 & 0x7FF0000000000000LL) == INFINITY )
  {
    if ( (_QWORD)v2 == 0x7FF0000000000000LL )
      return result;
    if ( (_QWORD)v2 != 0xFFF0000000000000uLL )
      return sub_140031D10(a1, a2, 3);
    return sub_140031D10(a1, a2, 2);
  }
  if ( *(double *)&v2 <= 0.0 )
  {
    if ( *(double *)&v2 != 0.0 )
      return sub_140031D10(a1, a2, 2);
    return sub_140031D10(a1, a2, 1);
  }
  v9 = *(double *)&v2 - 1.0;
  if ( v8 == -1023.0 )
  {
    v11 = v2 & xmmword_14003AE80 | xmmword_14003AF10;
    *(double *)&v11 = COERCE_DOUBLE(v2 & 0xFFFFFFFFFFFFFLL | 0x3FF0000000000000LL) - 1.0;
    v2 = v11 & xmmword_14003AE80;
  }
  v10 = _mm_add_epi64(_mm_slli_epi64((__m128i)(v2 & xmmword_14003AEA0), 1), (__m128i)(v2 & xmmword_14003AE90)).m128i_u64[0];
  result = v10;
  if ( fabs(v9) >= 0.0625 )
    return v10 >> 44;
  return result;
}


// === sub_14002078C @ 0x14002078c (size=0x575) ===
// Hidden C++ exception states: #wind=1
char __fastcall sub_14002078C(__int64 a1)
{
  __int64 v2; // rdx
  __int16 v3; // di
  int v4; // edx
  char v5; // al
  int v6; // edx
  int v7; // ecx
  __int64 v9; // r8
  int v10; // ecx
  __int16 v11; // ax
  __int16 v12; // dx
  char v13; // r9
  __int64 v14; // r8
  int v15; // r13d
  int v16; // r9d
  int v17; // edx
  __int64 v18; // rcx
  int v19; // edx
  __int64 *v20; // r14
  int *v21; // rdi
  __int64 v22; // rdx
  __int64 v23; // r8
  int v24; // ecx
  _QWORD *v25; // rcx
  int v26; // edx
  __int64 v27; // rsi
  int v28; // esi
  __int64 v29; // rdx
  __int16 v30; // r8
  __int64 v31; // rcx
  __int16 v32; // dx
  __int64 v33; // rcx
  __int64 v34; // rsi
  __int64 v35; // r12
  int v36; // r15d
  int v37; // eax
  __int16 v38; // r8
  __int64 v39; // rcx
  int v40; // ecx
  int *v41; // r8
  int i; // r9d
  __int64 v43; // rdx
  int v44; // ecx
  int v45; // [rsp+30h] [rbp-30h] BYREF
  _QWORD v46[2]; // [rsp+38h] [rbp-28h] BYREF
  __int64 v47; // [rsp+48h] [rbp-18h] BYREF

  v46[1] = -2;
  v2 = *(unsigned __int16 *)(a1 + 58);
  v3 = 120;
  if ( (unsigned int)v2 <= 0x64 )
  {
    if ( (_DWORD)v2 != 100 )
    {
      if ( (unsigned int)v2 <= 0x53 )
      {
        if ( (_DWORD)v2 != 83 )
        {
          v2 = (unsigned int)(v2 - 65);
          if ( (_DWORD)v2 != 0 )
          {
            v4 = v2 - 2;
            if ( v4 != 0 )
            {
              v2 = (unsigned int)(v4 - 2);
              if ( (_DWORD)v2 != 0 )
              {
                v2 = (unsigned int)(v2 - 1);
                if ( (unsigned int)v2 > 1 )
                  return 0;
              }
              goto LABEL_9;
            }
            goto LABEL_14;
          }
LABEL_9:
          v5 = sub_140021050(a1, v2);
          goto LABEL_38;
        }
        goto LABEL_34;
      }
      switch ( (_DWORD)v2 )
      {
        case 'X':
          goto LABEL_36;
        case 'Z':
          v5 = sub_140020D80();
          goto LABEL_38;
        case 'a':
          goto LABEL_9;
        case 'c':
LABEL_14:
          v5 = sub_1400213A0(a1, 0);
          goto LABEL_38;
        default:
          return 0;
      }
    }
    goto LABEL_24;
  }
  if ( (unsigned int)v2 > 0x6F )
  {
    switch ( (_DWORD)v2 )
    {
      case 'p':
        *(_DWORD *)(a1 + 48) = 16;
        *(_DWORD *)(a1 + 52) = 11;
LABEL_36:
        LOBYTE(v2) = 1;
LABEL_37:
        v5 = sub_14001EF04(a1, v2);
        goto LABEL_38;
      case 's':
LABEL_34:
        v5 = sub_1400215B8();
        goto LABEL_38;
      case 'u':
LABEL_25:
        v5 = sub_14001EAF4(a1, 0);
        goto LABEL_38;
      case 'x':
        v2 = 0;
        goto LABEL_37;
      default:
        return 0;
    }
  }
  if ( (_DWORD)v2 != 111 )
  {
    v2 = (unsigned int)(v2 - 101);
    if ( (_DWORD)v2 == 0 )
      goto LABEL_9;
    v2 = (unsigned int)(v2 - 1);
    if ( (_DWORD)v2 == 0 )
      goto LABEL_9;
    v2 = (unsigned int)(v2 - 1);
    if ( (_DWORD)v2 == 0 )
      goto LABEL_9;
    v6 = v2 - 2;
    if ( v6 != 0 )
    {
      if ( v6 == 5 )
      {
        v5 = sub_140021464();
        goto LABEL_38;
      }
      return 0;
    }
LABEL_24:
    *(_DWORD *)(a1 + 40) |= 0x10u;
    goto LABEL_25;
  }
  v7 = *(_DWORD *)(a1 + 40);
  if ( (v7 & 0x20) != 0 )
    *(_DWORD *)(a1 + 40) = v7 | 0x80;
  v5 = sub_14001E6E4(a1, 0);
LABEL_38:
  if ( v5 == 0 )
    return 0;
  if ( *(_BYTE *)(a1 + 56) == 0 )
  {
    LODWORD(v47) = 0;
    WORD2(v47) = 0;
    v9 = 0;
    v10 = *(_DWORD *)(a1 + 40);
    if ( (v10 & 0x10) != 0 )
    {
      if ( (v10 & 0x40) != 0 )
      {
        v11 = 45;
LABEL_44:
        LOWORD(v47) = v11;
LABEL_49:
        v9 = 1;
        goto LABEL_50;
      }
      if ( (*(_BYTE *)(a1 + 40) & 1) != 0 )
      {
        v11 = 43;
        goto LABEL_44;
      }
      if ( (v10 & 2) != 0 )
      {
        LOWORD(v47) = 32;
        goto LABEL_49;
      }
    }
LABEL_50:
    v12 = *(_WORD *)(a1 + 58);
    if ( ((v12 - 88) & 0xFFDF) != 0 || (v13 = 1, (v10 & 0x20) == 0) )
      v13 = 0;
    if ( v13 != 0 || ((v12 - 65) & 0xFFDF) == 0 )
    {
      *((_WORD *)&v47 + v9) = 48;
      v14 = v9 + 1;
      if ( v12 == 88 || v12 == 65 )
        v3 = 88;
      *((_WORD *)&v47 + v14) = v3;
      v9 = v14 + 1;
    }
    v15 = *(_DWORD *)(a1 + 44) - v9 - *(_DWORD *)(a1 + 72);
    if ( (v10 & 0xC) == 0 )
    {
      v16 = 0;
      if ( v15 > 0 )
      {
        v17 = *(_DWORD *)(a1 + 32);
        do
        {
          v18 = *(_QWORD *)(a1 + 1120);
          if ( *(_QWORD *)(v18 + 16) == *(_QWORD *)(v18 + 8) )
          {
            if ( *(_BYTE *)(v18 + 24) != 0 )
              v19 = v17 + 1;
            else
              v19 = -1;
            *(_DWORD *)(a1 + 32) = v19;
          }
          else
          {
            *(_DWORD *)(a1 + 32) = v17 + 1;
            ++*(_QWORD *)(v18 + 16);
            ***(_WORD ***)(a1 + 1120) = 32;
            **(_QWORD **)(a1 + 1120) += 2LL;
          }
          v17 = *(_DWORD *)(a1 + 32);
          if ( v17 == -1 )
            break;
          ++v16;
        }
        while ( v16 < v15 );
      }
    }
    v20 = (__int64 *)(a1 + 1120);
    v21 = (int *)(a1 + 32);
    sub_14002183C(a1 + 1120, &v47, v9, a1 + 32, *(_QWORD *)(a1 + 8));
    v24 = *(_DWORD *)(a1 + 40);
    if ( (v24 & 8) != 0 && (v24 & 4) == 0 )
    {
      v23 = 0;
      if ( v15 > 0 )
      {
        LODWORD(v22) = *v21;
        do
        {
          v25 = (_QWORD *)*v20;
          if ( *(_QWORD *)(*v20 + 16) == *(_QWORD *)(*v20 + 8) )
          {
            if ( *((_BYTE *)v25 + 24) != 0 )
              v26 = v22 + 1;
            else
              v26 = -1;
            *v21 = v26;
          }
          else
          {
            *v21 = v22 + 1;
            ++v25[2];
            **(_WORD **)*v20 = 48;
            *(_QWORD *)*v20 += 2LL;
          }
          v22 = (unsigned int)*v21;
          if ( (_DWORD)v22 == -1 )
            break;
          v23 = (unsigned int)(v23 + 1);
        }
        while ( (int)v23 < v15 );
      }
    }
    if ( *(_BYTE *)(a1 + 76) != 0 || *(int *)(a1 + 72) <= 0 )
    {
      sub_14002183C(a1 + 1120, *(_QWORD *)(a1 + 64), *(unsigned int *)(a1 + 72), a1 + 32, *(_QWORD *)(a1 + 8));
      goto LABEL_116;
    }
    v27 = *(_QWORD *)(a1 + 8);
    if ( *(_BYTE *)(v27 + 40) == 0 )
      sub_140021720(*(_QWORD *)(a1 + 8), v22, v23);
    if ( *(_DWORD *)(*(_QWORD *)(v27 + 24) + 12LL) == 65001 )
    {
      v46[0] = *(_QWORD *)(a1 + 64);
      v47 = 0;
      v28 = 0;
      if ( *(_DWORD *)(a1 + 72) == 0 )
      {
LABEL_116:
        v40 = *(_DWORD *)(a1 + 32);
        if ( v40 >= 0 && (*(_DWORD *)(a1 + 40) & 4) != 0 )
        {
          v41 = (int *)(a1 + 32);
          for ( i = 0; i < v15; ++i )
          {
            v43 = *(_QWORD *)(a1 + 1120);
            if ( *(_QWORD *)(v43 + 16) == *(_QWORD *)(v43 + 8) )
            {
              if ( *(_BYTE *)(v43 + 24) != 0 )
                v44 = v40 + 1;
              else
                v44 = -1;
              *v41 = v44;
            }
            else
            {
              *v41 = v40 + 1;
              ++*(_QWORD *)(v43 + 16);
              ***(_WORD ***)(a1 + 1120) = 32;
              **(_QWORD **)(a1 + 1120) += 2LL;
            }
            v40 = *v41;
            if ( *v41 == -1 )
              break;
          }
        }
        return 1;
      }
      while ( 1 )
      {
        v45 = 0;
        v29 = sub_140028A14((unsigned int)&v45, (unsigned int)v46, 2, (unsigned int)&v47, *(_QWORD *)(a1 + 8));
        if ( v29 == -1 )
          break;
        v30 = v45;
        v31 = *v20;
        if ( *(_QWORD *)(*v20 + 16) == *(_QWORD *)(*v20 + 8) )
        {
          if ( *(_BYTE *)(v31 + 24) != 0 )
            ++*v21;
          else
            *v21 = -1;
        }
        else
        {
          ++*v21;
          ++*(_QWORD *)(v31 + 16);
          **(_WORD **)*v20 = v30;
          *(_QWORD *)*v20 += 2LL;
        }
        if ( v29 == 2 )
        {
          v32 = HIWORD(v45);
          v33 = *v20;
          if ( *(_QWORD *)(*v20 + 16) == *(_QWORD *)(*v20 + 8) )
          {
            if ( *(_BYTE *)(v33 + 24) != 0 )
              ++*v21;
            else
              *v21 = -1;
          }
          else
          {
            ++*v21;
            ++*(_QWORD *)(v33 + 16);
            **(_WORD **)*v20 = v32;
            *(_QWORD *)*v20 += 2LL;
          }
          ++v28;
        }
        if ( ++v28 == *(_DWORD *)(a1 + 72) )
          goto LABEL_116;
      }
    }
    else
    {
      v34 = *(_QWORD *)(a1 + 8);
      if ( *(_BYTE *)(v34 + 40) == 0 )
        sub_140021720(*(_QWORD *)(a1 + 8), v22, v23);
      v35 = *(_QWORD *)(a1 + 64);
      v36 = 0;
      if ( *(_DWORD *)(a1 + 72) == 0 )
        goto LABEL_116;
      while ( 1 )
      {
        LOWORD(v45) = 0;
        v37 = sub_1400285B8(&v45, v35, *(int *)(*(_QWORD *)(v34 + 24) + 8LL), *(_QWORD *)(a1 + 8));
        if ( v37 <= 0 )
          break;
        v38 = v45;
        v39 = *v20;
        if ( *(_QWORD *)(*v20 + 16) == *(_QWORD *)(*v20 + 8) )
        {
          if ( *(_BYTE *)(v39 + 24) != 0 )
            ++*v21;
          else
            *v21 = -1;
        }
        else
        {
          ++*v21;
          ++*(_QWORD *)(v39 + 16);
          **(_WORD **)*v20 = v38;
          *(_QWORD *)*v20 += 2LL;
        }
        v35 += v37;
        if ( ++v36 == *(_DWORD *)(a1 + 72) )
          goto LABEL_116;
      }
    }
    *v21 = -1;
    goto LABEL_116;
  }
  return 1;
}


// === sub_140019AAC @ 0x140019aac (size=0x4fb) ===
__int64 __fastcall sub_140019AAC(__int64 a1, int a2, __int64 a3, __int64 a4, __int64 a5, char a6, int a7, __int64 a8)
{
  int v8; // r15d
  int v12; // edi
  _BYTE *v13; // rdx
  __int64 v14; // rcx
  _BYTE *v15; // rdx
  __int64 v16; // rax
  int v17; // eax
  __int64 result; // rax
  __int64 v19; // rdx
  __int64 v20; // rcx
  __int64 v21; // r8
  __int64 v22; // rdx
  __int64 v23; // rcx
  __int64 v24; // r8
  __int64 v25; // rdx
  __int64 v26; // rcx
  __int64 v27; // r8
  __int64 v28; // rdx
  __int64 v29; // rcx
  __int64 v30; // r8
  __int64 v31; // r15
  __int64 v32; // rdx
  __int64 v33; // rcx
  __int64 v34; // r8
  __int64 v35; // rdx
  __int64 v36; // rdx
  __int64 v37; // rcx
  unsigned int *v38; // r8
  __int64 v39; // r15
  int v40; // r12d
  int v41; // r15d
  __int64 v42; // r12
  _BYTE *v43; // r8
  __int64 v44; // rcx
  _BYTE *v45; // r8
  int v46; // eax
  __int64 v47; // rcx
  _BYTE *v48; // r8
  int v49; // eax
  __int64 v50; // rcx
  __int64 v51; // rdx
  __int64 v52; // rcx
  __int64 v53; // r8
  int v54; // [rsp+50h] [rbp-B0h]
  char v55; // [rsp+60h] [rbp-A0h]
  int v56; // [rsp+64h] [rbp-9Ch]
  __int32 v57; // [rsp+68h] [rbp-98h]
  int v58; // [rsp+6Ch] [rbp-94h]
  int *v59; // [rsp+70h] [rbp-90h]
  __int64 v61; // [rsp+80h] [rbp-80h]
  __m128i pExceptionObject; // [rsp+88h] [rbp-78h] BYREF
  __int64 v63; // [rsp+A0h] [rbp-60h]
  __m128i v64; // [rsp+A8h] [rbp-58h] BYREF
  unsigned int v65; // [rsp+C0h] [rbp-40h]
  _QWORD v66[5]; // [rsp+C8h] [rbp-38h] BYREF
  _DWORD v67[12]; // [rsp+F0h] [rbp-10h] BYREF
  _DWORD v68[20]; // [rsp+120h] [rbp+20h] BYREF

  v8 = a2;
  v63 = a8;
  v55 = 0;
  v12 = sub_140018D5C(a5, a4);
  if ( *(_DWORD *)(a4 + 72) != 0 )
  {
    if ( *(_DWORD *)(((__int64 (*)(void))_vcrt_getptd)() + 120) != -2 )
      goto LABEL_53;
    v12 = *(_DWORD *)(a4 + 72) - 2;
  }
  else if ( *(_DWORD *)(((__int64 (*)(void))_vcrt_getptd)() + 120) != -2 )
  {
    v12 = *(_DWORD *)(((__int64 (*)(void))_vcrt_getptd)() + 120);
    *(_DWORD *)(((__int64 (*)(void))_vcrt_getptd)() + 120) = -2;
  }
  if ( v12 < -1 )
    goto LABEL_53;
  if ( *(_DWORD *)(a5 + 8) != 0 )
  {
    v15 = (_BYTE *)(*(_QWORD *)(a4 + 8) + *(int *)(a5 + 8));
    v14 = *v15 & 0xF;
    v16 = byte_140034420[v14];
    LOBYTE(v14) = byte_140034420[v14 + 16];
    v13 = &v15[-v16];
    v17 = *((_DWORD *)v13 - 1) >> v14;
  }
  else
  {
    v17 = 0;
  }
  if ( v12 >= v17 )
    goto LABEL_53;
  if ( *(_DWORD *)a1 == -529697949
    && *(_DWORD *)(a1 + 24) == 4
    && (unsigned int)(*(_DWORD *)(a1 + 32) - 429065504) <= 2
    && *(_QWORD *)(a1 + 48) == 0 )
  {
    result = _vcrt_getptd(v14, v13, 0x140000000uLL);
    if ( *(_QWORD *)(result + 32) == 0 )
      return result;
    a1 = *(_QWORD *)(_vcrt_getptd(v20, v19, v21) + 32);
    v55 = 1;
    a3 = *(_QWORD *)(_vcrt_getptd(v23, v22, v24) + 40);
    sub_140018248(*(_QWORD *)(a1 + 56));
    if ( *(_DWORD *)a1 == -529697949
      && *(_DWORD *)(a1 + 24) == 4
      && (unsigned int)(*(_DWORD *)(a1 + 32) - 429065504) <= 2
      && *(_QWORD *)(a1 + 48) == 0 )
    {
      goto LABEL_53;
    }
    if ( *(_QWORD *)(_vcrt_getptd(v26, v25, v27) + 56) != 0 )
    {
      v31 = *(_QWORD *)(_vcrt_getptd(v29, v28, v30) + 56);
      *(_QWORD *)(_vcrt_getptd(v33, v32, v34) + 56) = 0;
      if ( (unsigned __int8)sub_14001B938(a1, v31) == 0 )
      {
        if ( (unsigned __int8)sub_14001BA28(v31) != 0 )
        {
          LOBYTE(v35) = 1;
          sub_1400183A8(a1, v35);
          sub_14001AD90(&pExceptionObject);
          throw (std::bad_exception *)&pExceptionObject;
        }
        terminate();
      }
      v8 = a2;
    }
  }
  sub_14001AC7C(v67, a5, *(_QWORD *)(a4 + 8));
  if ( *(_DWORD *)a1 == -529697949 && *(_DWORD *)(a1 + 24) == 4 && (unsigned int)(*(_DWORD *)(a1 + 32) - 429065504) <= 2 )
  {
    if ( v67[0] != 0 )
    {
      sub_140017C2C(&v64, v67, (unsigned int)v12, a4, a5, a7);
      pExceptionObject = v64;
      if ( v64.m128i_i32[2] < v65 )
      {
        v39 = v64.m128i_i64[0];
        v61 = v64.m128i_i64[0];
        v57 = pExceptionObject.m128i_i32[2];
        do
        {
          pExceptionObject = *(__m128i *)(v39 + 24);
          if ( pExceptionObject.m128i_i32[0] <= v12 && v12 <= pExceptionObject.m128i_i32[1] )
          {
            sub_14001AC00(v68, &pExceptionObject, *(_QWORD *)(a4 + 8), **(unsigned int **)(a4 + 16));
            v40 = 0;
            v56 = 0;
            v58 = v68[0];
            if ( v68[0] != 0 )
            {
              while ( 1 )
              {
                qmemcpy(v66, &v68[6], sizeof(v66));
                v59 = (int *)(*(int *)(*(_QWORD *)(a1 + 48) + 12LL) + sub_14001821C() + 4);
                v41 = *(_DWORD *)(sub_14001821C() + *(int *)(*(_QWORD *)(a1 + 48) + 12LL));
                if ( v41 > 0 )
                  break;
LABEL_38:
                sub_14001B1EC(v68);
                v56 = ++v40;
                if ( v40 == v58 )
                  goto LABEL_41;
              }
              while ( 1 )
              {
                v42 = *v59 + sub_14001821C();
                if ( (unsigned int)sub_14001A5F0(v66, v42, *(_QWORD *)(a1 + 48)) != 0 )
                  break;
                ++v59;
                if ( --v41 <= 0 )
                {
                  v40 = v56;
                  goto LABEL_38;
                }
              }
              LOBYTE(v54) = v55;
              sub_140019510(a1, a2, a3, a4, a5, (__int64)v66, v42, (__int64)&pExceptionObject, a7, v63, v54, a6);
LABEL_41:
              v39 = v61;
            }
          }
          v43 = *(_BYTE **)(v39 + 8);
          v44 = *v43 & 0xF;
          v45 = &v43[-byte_140034420[v44]];
          v46 = *((_DWORD *)v45 - 1) >> byte_140034420[v44 + 16];
          *(_QWORD *)(v39 + 8) = v45;
          *(_DWORD *)(v39 + 24) = v46;
          v47 = *v45 & 0xF;
          v48 = &v45[-byte_140034420[v47]];
          v49 = *((_DWORD *)v48 - 1) >> byte_140034420[v47 + 16];
          *(_QWORD *)(v39 + 8) = v48;
          *(_DWORD *)(v39 + 28) = v49;
          v50 = *v48 & 0xF;
          v38 = (unsigned int *)&v48[-byte_140034420[v50]];
          *(_DWORD *)(v39 + 32) = *(v38 - 1) >> byte_140034420[v50 + 16];
          v37 = (unsigned int)(v57 + 1);
          *(_QWORD *)(v39 + 8) = v38;
          v36 = *v38;
          *(_QWORD *)(v39 + 8) = v38 + 1;
          *(_DWORD *)(v39 + 36) = v36;
          v57 = v37;
        }
        while ( (unsigned int)v37 < v65 );
      }
    }
    if ( (*(_BYTE *)a5 & 0x40) != 0 && (unsigned __int8)sub_14001795C(a4, a5) == 0 )
    {
      *(_QWORD *)(_vcrt_getptd(v37, v36, v38) + 32) = a1;
      *(_QWORD *)(_vcrt_getptd(v52, v51, v53) + 40) = a3;
      terminate();
    }
  }
  else if ( v67[0] != 0 )
  {
    if ( a6 != 0 )
      goto LABEL_53;
    sub_14001A1C0(a1, v8, a3, a4, a5, v12, a7, a8);
  }
  result = _vcrt_getptd(v37, v36, v38);
  if ( *(_QWORD *)(result + 56) != 0 )
LABEL_53:
    sub_140023414();
  return result;
}


// === sub_140007799 @ 0x140007799 (size=0x4fb) ===
// local variable allocation has failed, the output may be wrong!
void __fastcall sub_140007799(double a1)
{
  unsigned __int64 v2; // rdi
  __m128i v3; // xmm1
  __m128i v4; // xmm0
  __int64 v5; // rdx
  __int64 v6; // rcx
  __m128i v7; // xmm0
  bool v8; // cc
  unsigned __int64 v9; // rdi
  unsigned __int64 v10; // rcx
  __m128i v11; // xmm0
  __int64 v12; // rdi
  __m128d v14; // xmm0
  __int64 v16; // rcx

  __asm { smsw    rcx }
  v2 = _mm_slli_epi32(*(__m128i *)&a1, 0x40u).m128i_u64[0] - 16;
  v3 = _mm_shufflehi_epi16((__m128i)0x1A4D638uLL, 109);
  v4 = _mm_unpackhi_epi8((__m128i)0x1A4D638uLL, v3);
  v5 = (unsigned int)_mm_movemask_epi8(v4) ^ 0x140007AB2LL;
  v6 = ((_RCX >> 31) + ((__int64)(v2 ^ ((unsigned int)v5 | 0x40)) >> 32))
     ^ ((__int64)(v2 ^ ((unsigned int)v5 | 0x40)) >> 32)
     | (_RCX >> 31);
  v7 = _mm_srli_epi64(v4, 0x40u);
  LODWORD(v2) = _mm_movemask_epi8(v7);
  v8 = (unsigned int)v2 <= 0x40uLL;
  v9 = (unsigned int)v2 - 64LL;
  if ( v8 )
    v9 = v6;
  v10 = (unsigned int)_mm_movemask_epi8(_mm_slli_epi64(v7, 0x40u)) - (v9 >> 63);
  v11 = (__m128i)(unsigned __int64)v5;
  v12 = v5 & v10;
  LOBYTE(v5) = 0;
  if ( __SETP__(0, 0) )
    v5 = v12;
  _R14D = _mm_movemask_pd((__m128d)_mm_unpacklo_epi16(v3, _mm_srli_si128(v11, 16)));
  v14 = (__m128d)(_mm_sub_epi64(_mm_shufflehi_epi16((__m128i)0x140A743E3uLL, 16), (__m128i)0xA6C754uLL).m128i_u64[0]
                & ((unsigned int)(-243907768 * _R14D) - (((unsigned __int16)_R14D < 0x10u) + v10)));
  _CL = 8;
  LOBYTE(_R14D) = 1;
  __asm { rcl     r14b, cl }
  v16 = (unsigned int)_mm_movemask_pd(v14);
  LOBYTE(v16) = _R14D;
  __asm { jmp     rcx }
}


// === sub_140012CBF @ 0x140012cbf (size=0x4e1) ===
void __fastcall sub_140012CBF(__int64 a1, __int64 a2, __int64 a3, __int64 a4, int a5, char a6)
{
  __int64 v6; // rax
  __m128 v8; // xmm0
  __int64 v9; // rdx
  unsigned __int64 v10; // xmm2_8
  __m128d v11; // xmm1
  unsigned __int64 v12; // rdx
  __int64 v13; // r8
  __int64 v14; // rcx
  __m128i v15; // xmm0
  __int64 v16; // r8
  bool v17; // cf
  __int64 v18; // rax

  v6 = 0x140A7D0ADLL;
  v17 = _bittestandset64(
          &v6,
          (unsigned __int8)_mm_movemask_ps((__m128)_mm_unpackhi_epi8(
                                                     (__m128i)0xFFFFFFFFFF5960C0uLL,
                                                     _mm_shufflelo_epi16((__m128i)0xFFFFFFFFFF5960C0uLL, 32))));
  __asm { smsw    rdx }
  v8 = (__m128)(_RDX >> 31);
  v9 = (unsigned int)_mm_movemask_ps(v8);
  LOBYTE(v9) = 0;
  v10 = _mm_max_epu8(
          _mm_cmpgt_epi8(_mm_shufflehi_epi16((__m128i)v8, 192), (__m128i)v8),
          _mm_srli_si128(_mm_slli_si128((__m128i)(v9 - v8.m128_u64[0]), 8), 8)).m128i_u64[0]
      | v8.m128_u64[0];
  v11 = (__m128d)_mm_and_ps((__m128)(v10 >> 63), (__m128)_mm_unpackhi_epi32((__m128i)v8, (__m128i)(v10 >> 63)));
  v12 = (unsigned int)_mm_movemask_pd(v11) - (v10 >> 63);
  v13 = (unsigned int)_mm_movemask_ps((__m128)_mm_unpacklo_epi8(
                                                (__m128i)v11,
                                                _mm_xor_si128(_mm_shufflehi_epi16((__m128i)v11, 16), (__m128i)v11)))
      - v12
      - 1;
  v14 = v13 & (v17 + v6 - 10919744);
  v15 = _mm_sub_epi16((__m128i)(unsigned __int64)v13, _mm_shufflehi_epi16((__m128i)(unsigned __int64)v13, 8));
  LODWORD(v13) = _mm_movemask_epi8(v15);
  v17 = __CFSHL__(v13, 1);
  v16 = (unsigned int)(2 * v13);
  if ( v17 || (_DWORD)v16 == 0 )
    v16 = v14;
  v17 = __CFSHL__((unsigned int)v6, 1);
  v18 = 2LL * (unsigned int)v6;
  if ( __SETP__((unsigned int)_mm_movemask_pd((__m128d)_mm_slli_si128(v15, 64)), 1) )
    v18 = v17 + 0x140012E05LL;
  __asm { jmp     rax }
}


// === sub_140014667 @ 0x140014667 (size=0x4d5) ===
// local variable allocation has failed, the output may be wrong!
void __fastcall sub_140014667(double a1, __int64 a2, __int64 a3, __int64 a4, char a5)
{
  __m128 v5; // xmm0
  unsigned __int64 v7; // rdi
  unsigned __int64 v8; // rdx
  unsigned int v9; // ecx
  __int64 v10; // r14
  bool v11; // of
  __int64 v12; // rcx
  unsigned int v13; // edx
  unsigned __int64 v14; // rcx
  char v15; // r8
  __int16 v16; // r9
  __m128i v17; // xmm0
  __m128i v18; // xmm3
  __int16 v19; // r14
  char v20; // zf
  __m128d inserted; // xmm0
  char v22; // dl
  __int64 v23; // rdi
  bool v24; // cf
  __m128i v25; // xmm2
  __m128i v26; // xmm3
  __m128i v27; // xmm0
  unsigned __int64 v28; // rcx

  v5 = (__m128)_mm_sad_epu8(*(__m128i *)&a1, _mm_shufflehi_epi16(_mm_shufflehi_epi16(*(__m128i *)&a1, 16), 16));
  __asm { smsw    rdi }
  v7 = _RDI >> 31;
  v8 = ~v7 + __CFSHL__(v5.m128_i16[0] - 1, 1) + (v5.m128_u64[0] << 6);
  v9 = _mm_movemask_ps(v5);
  v10 = v8 | v7;
  LOBYTE(v10) = __ROR1__(v8 | v7, 1);
  v11 = __OFADD__(32, v9);
  v12 = v9 + 32LL;
  if ( !v11 )
    v12 = v10;
  sub_140002AEC(v12);
  v19 = v13;
  if ( !v20 )
    v19 = v16;
  LOWORD(v13) = v19;
  inserted = (__m128d)_mm_insert_epi16(v17, v13, 16);
  v22 = v15 + (_mm_max_epu8(_mm_shufflehi_epi16((__m128i)v7, 64), (__m128i)inserted).m128i_u8[0] & 1) + v14;
  LODWORD(v23) = _mm_movemask_pd(inserted);
  v24 = (unsigned __int16)v23 < 0x10u;
  v23 = (unsigned int)v23;
  LOBYTE(v23) = (__int16)v23 >= 16;
  LOBYTE(v14) = v22;
  v25 = (__m128i)(-(__int64)(v14 >> 63)
                | (unsigned __int64)(unsigned int)_mm_movemask_ps((__m128)_mm_unpackhi_epi32(
                                                                            (__m128i)(v14 >> 63),
                                                                            (__m128i)(v14 >> 63))));
  v26 = (__m128i)(unsigned __int64)(-_mm_add_epi16(_mm_slli_si128(v18, 64), _mm_shufflehi_epi16(v25, 64)).m128i_i64[0]
                                  - 1);
  v27 = _mm_and_si128(
          (__m128i)((unsigned int)_mm_movemask_pd((__m128d)_mm_unpackhi_epi32((__m128i)inserted, (__m128i)0x25CC1BCuLL))
                  | 0x1400147EDuLL),
          v25);
  v28 = _mm_sub_epi8(v26, _mm_andnot_si128((__m128i)((unsigned __int64)v24 + v23 + 0x140014AFDLL), v26)).m128i_u64[0];
  if ( (_mm_movemask_epi8(_mm_srli_epi16(v27, 0x10u)) & 0x80u) == 0 )
    v28 |= v27.m128i_i64[0];
  __asm { jmp     rcx }
}


// === sub_14000A4B4 @ 0x14000a4b4 (size=0x4d0) ===
void __fastcall sub_14000A4B4()
{
  __int64 v0; // r15
  unsigned __int64 v2; // rcx
  int v3; // edx
  unsigned __int16 v4; // r14
  unsigned __int64 v5; // xmm1_8
  __m128 v6; // xmm0
  unsigned __int64 v7; // rdx
  __int64 v8; // rcx
  unsigned int v9; // esi
  __int64 v10; // r15
  char v11; // cc
  __m128i v12; // xmm1
  __int64 v13; // rcx

  __asm { smsw    rcx }
  v2 = _RCX >> 31;
  v3 = _mm_movemask_pd((__m128d)_mm_sub_epi16((__m128i)v2, _mm_shufflehi_epi16((__m128i)v2, 16)));
  if ( !_BitScanReverse(&v4, v3) )
    v3 = v2;
  v5 = _mm_add_epi8(
         _mm_slli_si128((__m128i)((unsigned int)(v3 - v2) - v2), 8),
         _mm_or_si128(_mm_shufflehi_epi16((__m128i)((unsigned int)(v3 - v2) - v2), 16), (__m128i)v2)).m128i_u64[0];
  v6 = (__m128)_mm_sub_epi16((__m128i)v5, _mm_shufflehi_epi16((__m128i)v5, 16));
  v7 = (unsigned int)_mm_movemask_ps(v6) - (v5 >> 63);
  LOBYTE(v0) = v7 != 0;
  v8 = (8 * v0) >> 1;
  v9 = _mm_movemask_ps(v6);
  v10 = v9;
  v11 = ((char)(v9 + v8) < 0) ^ __OFADD__((_BYTE)v9, (_BYTE)v8);
  if ( (char)(v9 + v8) >= 0 )
    v10 = -(__int64)v7;
  LOBYTE(v8) = v9 + v8;
  if ( !v11 )
    v8 = v10;
  v12 = _mm_sub_epi16(
          (__m128i)(((unsigned __int64)&loc_14001B809 ^ 0x182CDD2) - 25349586),
          _mm_andnot_si128((__m128i)v7, (__m128i)(((unsigned __int64)&loc_14001B809 ^ 0x182CDD2) - 25349586)));
  v13 = (unsigned int)_mm_movemask_ps(
                        _mm_xor_ps(
                          (__m128)_mm_shufflehi_epi16((__m128i)(unsigned __int64)(v8 - 1), 32),
                          (__m128)(unsigned __int64)(v8 - 1)))
      + ((v8 - 1) & ((unsigned int)_mm_movemask_epi8(_mm_andnot_si128(v12, v12)) | 0x14000A97FLL));
  __asm { jmp     rdx }
}


// === sub_1400195E4 @ 0x1400195e4 (size=0x4c5) ===
__int64 __fastcall sub_1400195E4(
        __int64 a1,
        __int64 a2,
        __int64 a3,
        __int64 a4,
        _DWORD *a5,
        char a6,
        int a7,
        __int64 a8)
{
  __int64 v8; // r12
  __int64 v9; // r15
  int v12; // eax
  __int64 v13; // rdx
  __int64 v14; // rcx
  __int64 v15; // r8
  int v16; // r14d
  __int64 result; // rax
  __int64 v18; // rdx
  __int64 v19; // rcx
  __int64 v20; // r8
  __int64 v21; // rdx
  __int64 v22; // rcx
  __int64 v23; // r8
  __int64 v24; // rdx
  __int64 v25; // rcx
  __int64 v26; // r8
  __int64 v27; // r15
  __int64 v28; // rdx
  __int64 v29; // rcx
  __int64 v30; // r8
  __int64 v31; // rdx
  unsigned int v32; // r13d
  __int64 v33; // r9
  unsigned __int32 v34; // r12d
  __int64 v35; // rax
  __m128i v36; // xmm0
  unsigned __int64 v37; // r15
  __int64 v38; // rax
  __int64 v39; // rax
  __int64 v40; // r8
  __int64 v41; // rax
  __int64 v42; // rdx
  int v43; // eax
  __int64 v44; // rdx
  __int64 v45; // rcx
  __int64 v46; // r8
  int v47; // [rsp+50h] [rbp-B0h]
  char v48; // [rsp+60h] [rbp-A0h]
  int v49; // [rsp+64h] [rbp-9Ch]
  __int64 v50; // [rsp+68h] [rbp-98h]
  int *v51; // [rsp+70h] [rbp-90h]
  __int64 v52; // [rsp+78h] [rbp-88h]
  __int64 v54; // [rsp+88h] [rbp-78h] BYREF
  __int64 v55; // [rsp+90h] [rbp-70h]
  __int64 v56; // [rsp+98h] [rbp-68h]
  __m128i v57; // [rsp+A0h] [rbp-60h] BYREF
  int v58; // [rsp+B0h] [rbp-50h]
  _QWORD v59[2]; // [rsp+B8h] [rbp-48h] BYREF
  __m128i v60; // [rsp+C8h] [rbp-38h]
  __m128i v61; // [rsp+D8h] [rbp-28h] BYREF
  unsigned __int32 v62; // [rsp+F0h] [rbp-10h]
  __int128 pExceptionObject; // [rsp+F8h] [rbp-8h] BYREF
  int v64; // [rsp+108h] [rbp+8h]

  v8 = a2;
  LODWORD(v9) = a3;
  v50 = a3;
  v56 = a8;
  v48 = 0;
  v12 = sub_14001B8A0(a2, a4, a5);
  v16 = v12;
  if ( v12 < -1 || v12 >= a5[1] )
    goto LABEL_54;
  if ( *(_DWORD *)a1 == -529697949
    && *(_DWORD *)(a1 + 24) == 4
    && (unsigned int)(*(_DWORD *)(a1 + 32) - 429065504) <= 2
    && *(_QWORD *)(a1 + 48) == 0 )
  {
    result = _vcrt_getptd(v14, v13, v15);
    if ( *(_QWORD *)(result + 32) == 0 )
      return result;
    a1 = *(_QWORD *)(_vcrt_getptd(v19, v18, v20) + 32);
    v48 = 1;
    v9 = *(_QWORD *)(_vcrt_getptd(v22, v21, v23) + 40);
    v50 = v9;
    sub_140018248(*(_QWORD *)(a1 + 56));
    if ( *(_DWORD *)a1 == -529697949
      && *(_DWORD *)(a1 + 24) == 4
      && (unsigned int)(*(_DWORD *)(a1 + 32) - 429065504) <= 2
      && *(_QWORD *)(a1 + 48) == 0 )
    {
      goto LABEL_54;
    }
    if ( *(_QWORD *)(_vcrt_getptd(v25, v24, v26) + 56) != 0 )
    {
      v27 = *(_QWORD *)(_vcrt_getptd(v14, v13, v15) + 56);
      *(_QWORD *)(_vcrt_getptd(v29, v28, v30) + 56) = 0;
      if ( (unsigned __int8)sub_14001B938(a1, v27) == 0 )
      {
        if ( (unsigned __int8)sub_14001BA28(v27) != 0 )
        {
          LOBYTE(v31) = 1;
          sub_1400183A8(a1, v31);
          sub_14001AD90(&pExceptionObject);
          throw (std::bad_exception *)&pExceptionObject;
        }
        terminate();
      }
      LODWORD(v9) = v50;
    }
  }
  v59[1] = *(_QWORD *)(a4 + 8);
  v59[0] = a5;
  if ( *(_DWORD *)a1 == -529697949 && *(_DWORD *)(a1 + 24) == 4 && (unsigned int)(*(_DWORD *)(a1 + 32) - 429065504) <= 2 )
  {
    v32 = 0;
    if ( a5[3] != 0 )
    {
      sub_140017AEC((unsigned int)&v61, (unsigned int)v59, v16, a4, (__int64)a5);
      v60 = v61;
      if ( v61.m128i_i32[2] < v62 )
      {
        v33 = v61.m128i_i64[0];
        v34 = v60.m128i_u32[2];
        v52 = v61.m128i_i64[0];
        do
        {
          v13 = *(int *)(*(_QWORD *)v60.m128i_i64[0] + 16LL);
          v35 = *(_QWORD *)(v33 + 8);
          v15 = v13 + 20LL * v34;
          v36 = *(__m128i *)(v15 + v35);
          v14 = *(int *)(v15 + v35 + 16);
          v58 = *(_DWORD *)(v15 + v35 + 16);
          v57 = v36;
          if ( _mm_cvtsi128_si32(v36) <= v16 && v16 <= v57.m128i_i32[1] )
          {
            v13 = *(_QWORD *)(a4 + 8) + v14;
            v37 = HIDWORD(v57.m128i_i64[1]);
            v55 = v13;
            if ( v57.m128i_i32[3] != 0 )
            {
              while ( 1 )
              {
                pExceptionObject = *(_OWORD *)(v13 + 20LL * v32);
                v64 = *(_DWORD *)(v13 + 20LL * v32 + 16);
                v51 = (int *)(*(int *)(*(_QWORD *)(a1 + 48) + 12LL) + sub_14001821C() + 4);
                v38 = sub_14001821C();
                v13 = *(int *)(*(_QWORD *)(a1 + 48) + 12LL);
                v14 = *(unsigned int *)(v38 + v13);
                v49 = v14;
                if ( (int)v14 > 0 )
                  break;
LABEL_29:
                if ( ++v32 == (_DWORD)v37 )
                  goto LABEL_32;
                v13 = v55;
              }
              while ( 1 )
              {
                v39 = sub_14001821C();
                v40 = *(_QWORD *)(a1 + 48);
                v54 = *v51 + v39;
                if ( (unsigned int)sub_14001A4B0(&pExceptionObject, v54, v40) != 0 )
                  break;
                ++v51;
                if ( --v49 <= 0 )
                  goto LABEL_29;
              }
              LOBYTE(v47) = v48;
              sub_14001943C(
                a1,
                a2,
                v50,
                a4,
                (__int64)a5,
                (__int64)&pExceptionObject,
                v54,
                (__int64)&v57,
                a7,
                v56,
                v47,
                a6);
LABEL_32:
              v33 = v52;
            }
            v32 = 0;
          }
          ++v34;
        }
        while ( v34 < v62 );
        v8 = a2;
      }
    }
    if ( (*a5 & 0x1FFFFFFFu) >= 0x19930521 )
    {
      if ( a5[8] != 0 && (v41 = sub_140018208(), (v14 = (int)a5[8]) + v41 != 0)
        || (a5[9] & 4) != 0 && (unsigned __int8)sub_140017930(a4, a5) == 0 )
      {
        if ( (a5[9] & 4) != 0 )
        {
          *(_QWORD *)(_vcrt_getptd(v14, v13, v15) + 32) = a1;
          *(_QWORD *)(_vcrt_getptd(v45, v44, v46) + 40) = v50;
          terminate();
        }
        if ( a5[8] != 0 )
          v42 = (int)a5[8] + sub_140018208();
        else
          v42 = 0;
        if ( (unsigned __int8)sub_14001B938(a1, v42) == 0 )
        {
          v43 = sub_1400179FC(v8, a4, a5, &v54);
          sub_140017D94(v8, a1, v50, v43, 0, (__int64)a5, -1, -1, 0, a4, a6);
        }
      }
    }
  }
  else if ( a5[3] != 0 )
  {
    if ( a6 != 0 )
      goto LABEL_54;
    sub_140019FA8(a1, v8, v9, a4, (__int64)a5, v16, a7, a8);
  }
  result = _vcrt_getptd(v14, v13, v15);
  if ( *(_QWORD *)(result + 56) != 0 )
LABEL_54:
    sub_140023414();
  return result;
}


// === sub_140009396 @ 0x140009396 (size=0x497) ===
// local variable allocation has failed, the output may be wrong!
void __fastcall sub_140009396(double a1)
{
  bool v1; // cf
  __int64 v2; // rax
  __int64 v3; // rtt
  __m128 v4; // xmm1
  unsigned __int64 v5; // rdx
  unsigned __int64 v7; // r8
  unsigned __int64 v8; // r9
  char v9; // of
  unsigned __int64 v10; // r8
  __m128i v11; // xmm0

  v2 = (unsigned int)_mm_movemask_ps(*(__m128 *)&a1);
  v1 = __CFSHL__(v2, 1);
  LOWORD(v2) = 2 * v2;
  v3 = __CFADD__(v1, 0x142B4C167LL) | (unsigned __int8)__CFADD__(v1 + 0x142B4C167LL, -45362326);
  if ( !__OFADD__(106, v3 + 8) && v3 != -114 )
    v2 = v1 + 0x1400094D1LL;
  v4 = (__m128)_mm_shufflehi_epi16(_mm_srli_si128((__m128i)0x29BD6AFuLL, 8), 16);
  v5 = (_mm_movemask_ps(v4) & 1)
     + (unsigned __int64)(unsigned int)_mm_movemask_epi8(_mm_unpackhi_epi16((__m128i)0x29BD6AFuLL, (__m128i)v4))
     + 0x1400097F7LL;
  __asm { smsw    r9 }
  v7 = (_R9 >> 31)
     | ((unsigned int)_mm_movemask_pd((__m128d)_mm_packs_epi16((__m128i)(_R9 >> 31), (__m128i)(_R9 >> 31))) - (_R9 >> 31));
  v8 = 31;
  if ( !v9 )
    v8 = v7;
  v10 = (unsigned int)_mm_movemask_epi8((__m128i)0LL) - (v8 >> 63);
  v11 = _mm_cmpeq_epi16((__m128i)0LL, _mm_shufflehi_epi16((__m128i)0LL, 217));
  __asm { jmp     rax }
}


// === sub_140025248 @ 0x140025248 (size=0x493) ===
__int64 __fastcall sub_140025248(__int64 a1, int a2, _BYTE *a3, int a4, __int64 a5)
{
  _BYTE *v5; // rsi
  __int64 v6; // r14
  __int64 v8; // r13
  __int64 v9; // r15
  unsigned __int64 v10; // r12
  __int64 v11; // rdx
  __int64 v12; // r8
  int v13; // edi
  __int64 v14; // r10
  int v15; // ecx
  __int64 v16; // r11
  int v17; // edx
  int v18; // r12d
  int v19; // edx
  __int64 v20; // r14
  _BYTE *v21; // rcx
  int v22; // r12d
  __int64 v23; // r8
  __int64 v24; // r9
  __int64 v25; // rcx
  _BYTE *v26; // rdx
  __int64 i; // rdx
  __int64 v28; // r13
  __int64 v29; // r9
  int v30; // r14d
  __int64 v31; // r8
  char v32; // cl
  __int64 v33; // r8
  _BYTE *v34; // rdx
  __int64 v35; // r9
  unsigned int v36; // eax
  unsigned int v37; // r14d
  __int64 v38; // r12
  _BYTE *v39; // rsi
  __int64 v40; // r8
  __int64 v41; // r10
  __int16 v43[2]; // [rsp+48h] [rbp-71h] BYREF
  int v44; // [rsp+4Ch] [rbp-6Dh] BYREF
  unsigned int v45; // [rsp+50h] [rbp-69h] BYREF
  unsigned __int64 v46; // [rsp+58h] [rbp-61h]
  __int64 v47; // [rsp+60h] [rbp-59h]
  __int64 v48; // [rsp+68h] [rbp-51h] BYREF
  int v49; // [rsp+70h] [rbp-49h]
  int v50; // [rsp+74h] [rbp-45h]
  _BYTE *v51; // [rsp+78h] [rbp-41h]
  __int64 v52; // [rsp+80h] [rbp-39h]
  __int64 v53; // [rsp+88h] [rbp-31h] BYREF
  _BYTE *v54; // [rsp+90h] [rbp-29h] BYREF
  _BYTE *v55; // [rsp+98h] [rbp-21h] BYREF
  __int64 v56; // [rsp+A0h] [rbp-19h]
  __int64 v57; // [rsp+A8h] [rbp-11h]
  __int64 v58; // [rsp+B0h] [rbp-9h]
  _BYTE v59[8]; // [rsp+B8h] [rbp-1h] BYREF
  _BYTE v60[8]; // [rsp+C0h] [rbp+7h] BYREF
  char v61[8]; // [rsp+C8h] [rbp+Fh] BYREF

  v58 = -2;
  v5 = a3;
  v51 = a3;
  v6 = a2;
  v47 = a5;
  v8 = (__int64)a2 >> 6;
  v52 = v8;
  v9 = 9LL * (a2 & 0x3F);
  v56 = *(_QWORD *)(qword_140052570[v8] + 72LL * (a2 & 0x3F) + 40);
  v10 = (unsigned __int64)&a3[a4];
  v46 = v10;
  v49 = MEMORY[0x50D5E]();
  v13 = 0;
  v14 = a5;
  if ( *(_BYTE *)(a5 + 40) == 0 )
  {
    sub_140021720(v47, v11, v12);
    v14 = v47;
  }
  v15 = *(_DWORD *)(*(_QWORD *)(v14 + 24) + 12LL);
  v50 = v15;
  *(_QWORD *)a1 = 0;
  *(_DWORD *)(a1 + 8) = 0;
  if ( (unsigned __int64)v51 < v10 )
  {
    v16 = v6 >> 6;
    v57 = v6 >> 6;
    v17 = 0;
    while ( 1 )
    {
      LOBYTE(v43[0]) = *v5;
      v44 = 0;
      v18 = 1;
      if ( v15 == 65001 )
      {
        v19 = 0;
        v20 = 0;
        v21 = (_BYTE *)(qword_140052570[v16] + 8 * v9 + 62);
        do
        {
          if ( *v21 == 0 )
            break;
          ++v19;
          ++v20;
          ++v21;
        }
        while ( v20 < 5 );
        if ( v20 <= 0 )
        {
          v28 = byte_1400512D0[(unsigned __int8)*v5];
          v29 = v46 - (_QWORD)v5;
          if ( (int)v28 + 1 > (__int64)(v46 - (_QWORD)v5) )
          {
            if ( v29 > 0 )
            {
              v40 = 0;
              v41 = v52;
              do
              {
                *(_BYTE *)(v40 + 8 * v9 + qword_140052570[v41] + 62) = v5[v40];
                ++v13;
                ++v40;
              }
              while ( v13 < v29 );
            }
            *(_DWORD *)(a1 + 4) += v29;
            return a1;
          }
          v48 = 0;
          v55 = v5;
          v30 = ((_DWORD)v28 == 3) + 1;
          if ( sub_140028A14((unsigned int)&v44, (unsigned int)&v55, v30, (unsigned int)&v48, v14) == -1 )
            return a1;
          v5 += v28;
          v18 = v30;
          v8 = v52;
        }
        else
        {
          v22 = byte_1400512D0[*(unsigned __int8 *)(qword_140052570[v8] + 8 * v9 + 62)] + 1;
          LODWORD(v48) = v22 - v19;
          v23 = v46 - (_QWORD)v5;
          v24 = v22 - v19;
          if ( v24 > (__int64)(v46 - (_QWORD)v5) )
          {
            if ( v23 > 0 )
            {
              v39 = &v5[-v20];
              do
              {
                *(_BYTE *)(v20 + 8 * v9 + qword_140052570[v8] + 62) = v39[v20];
                ++v13;
                ++v20;
              }
              while ( v13 < v23 );
            }
            *(_DWORD *)(a1 + 4) += v23;
            return a1;
          }
          v25 = 0;
          v26 = (_BYTE *)(qword_140052570[v16] + 8 * v9 + 62);
          do
            v59[v25++] = *v26++;
          while ( v25 < v20 );
          if ( v24 > 0 )
          {
            sub_14001C220((unsigned __int64)&v59[v20], (unsigned __int64)v5, v24, v24);
            v14 = v47;
          }
          for ( i = 0; i < v20; ++i )
            *(_BYTE *)(i + 8 * v9 + qword_140052570[v8] + 62) = 0;
          v53 = 0;
          v54 = v59;
          v18 = (v22 == 4) + 1;
          if ( sub_140028A14((unsigned int)&v44, (unsigned int)&v54, v18, (unsigned int)&v53, v14) == -1 )
            return a1;
          v5 += (int)v48 - 1;
        }
      }
      else
      {
        v31 = qword_140052570[v8];
        v32 = *(_BYTE *)(v31 + 8 * v9 + 61);
        if ( (v32 & 4) != 0 )
        {
          v60[0] = *(_BYTE *)(v31 + 8 * v9 + 62);
          v60[1] = *v5;
          *(_BYTE *)(v31 + 8 * v9 + 61) = v32 & 0xFB;
          v33 = 2;
          v34 = v60;
          goto LABEL_29;
        }
        v35 = (unsigned __int8)*v5;
        if ( *(__int16 *)(**(_QWORD **)(v14 + 24) + 2 * v35) >= 0 )
        {
          v33 = 1;
          v34 = v5;
LABEL_29:
          if ( (unsigned int)sub_1400285B8(&v44, v34, v33, v14) == -1 )
            return a1;
          goto LABEL_30;
        }
        if ( (unsigned __int64)(v5 + 1) >= v46 )
        {
          *(_BYTE *)(v31 + 8 * v9 + 62) = v35;
          *(_BYTE *)(qword_140052570[v8] + 8 * v9 + 61) |= 4u;
          *(_DWORD *)(a1 + 4) = v17 + 1;
          return a1;
        }
        if ( (unsigned int)sub_1400285B8(&v44, v5, 2, v14) == -1 )
          return a1;
        ++v5;
      }
LABEL_30:
      ++v5;
      v36 = sub_14002A8C4(v49, 0, (unsigned int)&v44, v18, (unsigned int)v61, 5, 0, 0);
      v37 = v36;
      if ( v36 == 0 )
        return a1;
      v45 = 0;
      v38 = v56;
      if ( (unsigned int)MEMORY[0x50C70](v56, v61, v36, &v45, 0) == 0 )
      {
LABEL_48:
        *(_DWORD *)a1 = MEMORY[0x50B4E]();
        return a1;
      }
      v17 = (_DWORD)v5 + *(_DWORD *)(a1 + 8) - (_DWORD)v51;
      *(_DWORD *)(a1 + 4) = v17;
      if ( v45 < v37 )
        return a1;
      if ( LOBYTE(v43[0]) == 10 )
      {
        v43[0] = 13;
        if ( (unsigned int)MEMORY[0x50C70](v38, v43, 1, &v45, 0) == 0 )
          goto LABEL_48;
        if ( v45 == 0 )
          return a1;
        ++*(_DWORD *)(a1 + 8);
        v17 = ++*(_DWORD *)(a1 + 4);
      }
      if ( (unsigned __int64)v5 >= v46 )
        return a1;
      v14 = v47;
      v16 = v57;
      v15 = v50;
    }
  }
  return a1;
}


// === sub_14002D9D0 @ 0x14002d9d0 (size=0x48c) ===
__int64 __fastcall sub_14002D9D0(unsigned int *a1, unsigned int *a2)
{
  unsigned int v4; // edi
  __int64 v5; // r10
  __int64 v6; // rbp
  unsigned __int64 v7; // r12
  unsigned int v8; // ebp
  unsigned int v9; // ebx
  unsigned int v11; // ebx
  __int64 v12; // rdi
  unsigned __int64 v13; // r14
  __int64 v14; // rax
  unsigned __int64 v15; // rtt
  __int64 v16; // rdx
  int v17; // r8d
  int v18; // r9d
  signed __int64 v19; // r11
  unsigned int *v20; // rcx
  unsigned int v21; // r9d
  unsigned int v22; // r11d
  bool v23; // zf
  int v24; // eax
  int v25; // ebx
  char v26; // r14
  unsigned int v27; // eax
  unsigned int v28; // r9d
  unsigned int v29; // r11d
  int v30; // r12d
  __int64 v31; // r11
  __int64 v32; // r13
  unsigned int v33; // edx
  __int64 v34; // r11
  unsigned __int64 v35; // r8
  unsigned __int64 v36; // r9
  unsigned __int64 v37; // r8
  unsigned __int64 v38; // rax
  unsigned __int64 v39; // rax
  unsigned __int64 v40; // r10
  unsigned int v41; // r11d
  unsigned int *v42; // r14
  __int64 v43; // rax
  unsigned __int64 v44; // r10
  unsigned int v45; // r8d
  __int64 v46; // rcx
  unsigned int v47; // eax
  unsigned __int64 v48; // rdx
  unsigned int *v49; // r11
  unsigned int v50; // r10d
  unsigned __int64 v51; // r8
  __int64 v52; // rcx
  unsigned int *v53; // rdx
  unsigned __int64 v54; // r8
  unsigned int v55; // r10d
  unsigned int i; // ecx
  __int64 v57; // rax
  unsigned __int64 v58; // [rsp+20h] [rbp-238h]
  unsigned __int64 v59; // [rsp+28h] [rbp-230h]
  __int64 v60; // [rsp+30h] [rbp-228h]
  char v61; // [rsp+38h] [rbp-220h]
  _BYTE v62[468]; // [rsp+44h] [rbp-214h] BYREF
  char v63; // [rsp+260h] [rbp+8h]
  unsigned int v65; // [rsp+270h] [rbp+18h]
  unsigned int v66; // [rsp+278h] [rbp+20h]

  if ( *a1 != 0 )
  {
    v4 = *a2;
    if ( *a2 != 0 )
    {
      v5 = *a1 - 1;
      v6 = v4 - 1;
      if ( v4 == 1 )
      {
        v7 = a2[1];
        v8 = 0;
        if ( (_DWORD)v7 == 1 )
        {
          v9 = a1[1];
          *a1 = 0;
          sub_14002F0DC(a1 + 1, 460, v62, 0);
          return v9;
        }
        else if ( *a1 == 1 )
        {
          v11 = a1[1];
          *a1 = 0;
          sub_14002F0DC(a1 + 1, 460, v62, 0);
          a1[1] = v11 % (unsigned int)v7;
          LOBYTE(v8) = v11 % (unsigned int)v7 != 0;
          *a1 = v8;
          return v11 / (unsigned int)v7;
        }
        else
        {
          v12 = 0;
          v13 = 0;
          if ( *a1 != 0 )
          {
            do
            {
              v14 = a1[v5 + 1];
              v5 = (unsigned int)(v5 - 1);
              v15 = (v13 << 32) | v14;
              v13 = v15 % v7;
              v12 = (unsigned int)(v15 / v7) + (v12 << 32);
            }
            while ( (_DWORD)v5 != -1 );
          }
          *a1 = 0;
          sub_14002F0DC(a1 + 1, 460, v62, 0);
          *(_QWORD *)(a1 + 1) = v13;
          LOBYTE(v8) = HIDWORD(v13) != 0;
          *a1 = v8 + 1;
          return v12;
        }
      }
      if ( (unsigned int)v6 <= (unsigned int)v5 )
      {
        v16 = (int)v5;
        v17 = v5 - v6;
        v18 = *a1 - 1;
        if ( (int)v5 < (__int64)((int)v5 - (int)v6) )
          goto LABEL_18;
        v19 = (char *)&a2[-v17] - (char *)a1;
        v20 = &a1[(int)v5 + 1];
        while ( *(unsigned int *)((char *)v20 + v19) == *v20 )
        {
          --v18;
          --v16;
          --v20;
          if ( v16 < v17 )
            goto LABEL_18;
        }
        if ( a2[v18 - v17 + 1] < a1[v18 + 1] )
LABEL_18:
          ++v17;
        if ( v17 != 0 )
        {
          v21 = a2[v6 + 1];
          v22 = a2[v4 - 1];
          v23 = !_BitScanReverse((unsigned int *)&v24, v21);
          v65 = v22;
          if ( v23 )
          {
            v25 = 32;
            v63 = 0;
            v26 = 0;
            goto LABEL_24;
          }
          v25 = 31 - v24;
          v26 = 32 - (31 - v24);
          v63 = v26;
          if ( v24 != 31 )
          {
LABEL_24:
            v27 = v21 << v25;
            v28 = v22 >> v26;
            v29 = v22 << v25;
            v21 = v27 | v28;
            v65 = v29;
            if ( v4 > 2 )
              v65 = (a2[v4 - 2] >> v26) | v29;
          }
          v30 = v17 - 1;
          v60 = 0;
          v31 = 0;
          if ( v17 - 1 >= 0 )
          {
            v61 = v26;
            v32 = v30 + v4;
            v59 = v21;
            do
            {
              if ( (unsigned int)v32 > (unsigned int)v5 )
                v33 = 0;
              else
                v33 = a1[v32 + 1];
              v66 = v33;
              v34 = a1[(unsigned int)(v32 - 2) + 1];
              LODWORD(v58) = a1[(unsigned int)(v32 - 1) + 1];
              HIDWORD(v58) = v33;
              if ( v25 != 0 )
              {
                v35 = (v58 << v25) | ((unsigned __int64)(unsigned int)v34 >> v61);
                v34 = (unsigned int)((_DWORD)v34 << v25);
                if ( (unsigned int)v32 >= 3 )
                  v34 = (a1[(unsigned int)(v32 - 3) + 1] >> v26) | (unsigned int)v34;
              }
              else
              {
                v35 = v58;
              }
              v36 = v35 / v59;
              v37 = (unsigned int)(v35 % v59);
              if ( v36 > 0xFFFFFFFF )
              {
                v38 = v36 - 0xFFFFFFFF;
                v36 = 0xFFFFFFFFLL;
                v37 += v59 * v38;
              }
              if ( v37 <= 0xFFFFFFFF )
              {
                v39 = v36 * v65;
                do
                {
                  if ( v39 <= (v34 | (v37 << 32)) )
                    break;
                  --v36;
                  v39 -= v65;
                  v37 += v59;
                }
                while ( v37 <= 0xFFFFFFFF );
                v26 = v63;
              }
              if ( v36 != 0 )
              {
                v40 = 0;
                v41 = 0;
                if ( v4 != 0 )
                {
                  v42 = a2 + 1;
                  do
                  {
                    v43 = *v42++;
                    v44 = v36 * v43 + v40;
                    v45 = v44;
                    v46 = v41 + v30;
                    v47 = a1[v46 + 1];
                    v48 = HIDWORD(v44);
                    v40 = HIDWORD(v44) + 1;
                    if ( v47 >= v45 )
                      v40 = v48;
                    ++v41;
                    a1[v46 + 1] = v47 - v45;
                  }
                  while ( v41 < v4 );
                  v26 = v63;
                }
                v49 = a2 + 1;
                if ( v66 < v40 )
                {
                  v50 = 0;
                  if ( v4 != 0 )
                  {
                    v51 = 0;
                    do
                    {
                      v52 = *v49;
                      v53 = &a1[v50 + v30];
                      ++v50;
                      ++v49;
                      v54 = v52 + v53[1] + v51;
                      v53[1] = v54;
                      v51 = HIDWORD(v54);
                    }
                    while ( v50 < v4 );
                  }
                  LODWORD(v36) = v36 - 1;
                }
                LODWORD(v5) = v32 - 1;
              }
              v32 = (unsigned int)(v32 - 1);
              v31 = (unsigned int)v36 + (v60 << 32);
              --v30;
              v60 = v31;
            }
            while ( v30 >= 0 );
          }
          v55 = v5 + 1;
          for ( i = v55; i < *a1; a1[v57 + 1] = 0 )
            v57 = i++;
          for ( *a1 = v55; v55 != 0; *a1 = v55 )
          {
            if ( a1[v55--] != 0 )
              break;
          }
          return v31;
        }
      }
    }
  }
  return 0;
}


