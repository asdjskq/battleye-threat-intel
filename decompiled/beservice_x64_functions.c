// Hex-Rays 9.5 Decompilation of BEService.exe (service-devirted.exe)

// === BE_MD5_Transform @ 0x140001020 ===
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


// === BE_MD5_Init @ 0x140001920 ===
__int64 __fastcall BE_MD5_Init(__int64 a1)
{
  *(_DWORD *)(a1 + 8) = 1732584193;
  *(_QWORD *)a1 = 0;
  *(_DWORD *)(a1 + 12) = -271733879;
  *(_DWORD *)(a1 + 16) = -1732584194;
  *(_DWORD *)(a1 + 20) = 271733878;
  return 0;
}


// === BE_MD5_Update @ 0x140001950 ===
__int64 __fastcall BE_MD5_Update(_DWORD *a1, int *a2, int a3)
{
  int v3; // esi
  unsigned int v6; // edi
  unsigned int v7; // r9d
  __int64 result; // rax
  int v9; // edx
  int v10; // r15d
  unsigned __int64 v11; // rdi

  v3 = a3;
  v6 = (*a1 >> 3) & 0x3F;
  v7 = 8 * a3;
  if ( a3 <= 0 )
    return result;
  result = *a1 + v7;
  v9 = a1[1] + ((unsigned int)a3 >> 29);
  a1[1] = v9;
  *a1 = result;
  if ( (unsigned int)result < v7 )
  {
    result = (unsigned int)(v9 + 1);
    a1[1] = result;
  }
  if ( v6 == 0 )
    goto LABEL_9;
  v10 = a3;
  if ( (int)(v6 + a3) > 64 )
    v10 = 64 - v6;
  sub_14001C220((char *)a1 + v6 + 24, a2, v10);
  result = v10 + v6;
  if ( (int)result >= 64 )
  {
    a2 = (int *)((char *)a2 + v10);
    v3 -= v10;
    result = BE_MD5_Transform(a1, a1 + 6);
LABEL_9:
    if ( v3 >= 64 )
    {
      v11 = (unsigned __int64)(unsigned int)v3 >> 6;
      v3 += -64 * ((unsigned int)v3 >> 6);
      do
      {
        result = BE_MD5_Transform(a1, a2);
        a2 += 16;
        --v11;
      }
      while ( v11 != 0 );
    }
    if ( v3 != 0 )
      return sub_14001C220(a1 + 6, a2, v3);
  }
  return result;
}


