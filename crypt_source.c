#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include <gmp.h>

static const uint8_t sbox[256] = {
    0x63,0x7c,0x77,0x7b,0xf2,0x6b,0x6f,0xc5,0x30,0x01,0x67,0x2b,0xfe,0xd7,0xab,0x76,
    0xca,0x82,0xc9,0x7d,0xfa,0x59,0x47,0xf0,0xad,0xd4,0xa2,0xaf,0x9c,0xa4,0x72,0xc0,
    0xb7,0xfd,0x93,0x26,0x36,0x3f,0xf7,0xcc,0x34,0xa5,0xe5,0xf1,0x71,0xd8,0x31,0x15,
    0x04,0xc7,0x23,0xc3,0x18,0x96,0x05,0x9a,0x07,0x12,0x80,0xe2,0xeb,0x27,0xb2,0x75,
    0x09,0x83,0x2c,0x1a,0x1b,0x6e,0x5a,0xa0,0x52,0x3b,0xd6,0xb3,0x29,0xe3,0x2f,0x84,
    0x53,0xd1,0x00,0xed,0x20,0xfc,0xb1,0x5b,0x6a,0xcb,0xbe,0x39,0x4a,0x4c,0x58,0xcf,
    0xd0,0xef,0xaa,0xfb,0x43,0x4d,0x33,0x85,0x45,0xf9,0x02,0x7f,0x50,0x3c,0x9f,0xa8,
    0x51,0xa3,0x40,0x8f,0x92,0x9d,0x38,0xf5,0xbc,0xb6,0xda,0x21,0x10,0xff,0xf3,0xd2,
    0xcd,0x0c,0x13,0xec,0x5f,0x97,0x44,0x17,0xc4,0xa7,0x7e,0x3d,0x64,0x5d,0x19,0x73,
    0x60,0x81,0x4f,0xdc,0x22,0x2a,0x90,0x88,0x46,0xee,0xb8,0x14,0xde,0x5e,0x0b,0xdb,
    0xe0,0x32,0x3a,0x0a,0x49,0x06,0x24,0x5c,0xc2,0xd3,0xac,0x62,0x91,0x95,0xe4,0x79,
    0xe7,0xc8,0x37,0x6d,0x8d,0xd5,0x4e,0xa9,0x6c,0x56,0xf4,0xea,0x65,0x7a,0xae,0x08,
    0xba,0x78,0x25,0x2e,0x1c,0xa6,0xb4,0xc6,0xe8,0xdd,0x74,0x1f,0x4b,0xbd,0x8b,0x8a,
    0x70,0x3e,0xb5,0x66,0x48,0x03,0xf6,0x0e,0x61,0x35,0x57,0xb9,0x86,0xc1,0x1d,0x9e,
    0xe1,0xf8,0x98,0x11,0x69,0xd9,0x8e,0x94,0x9b,0x1e,0x87,0xe9,0xce,0x55,0x28,0xdf,
    0x8c,0xa1,0x89,0x0d,0xbf,0xe6,0x42,0x68,0x41,0x99,0x2d,0x0f,0xb0,0x54,0xbb,0x16
};
static const uint8_t inv_sbox[256] = {
    0x52,0x09,0x6a,0xd5,0x30,0x36,0xa5,0x38,0xbf,0x40,0xa3,0x9e,0x81,0xf3,0xd7,0xfb,
    0x7c,0xe3,0x39,0x82,0x9b,0x2f,0xff,0x87,0x34,0x8e,0x43,0x44,0xc4,0xde,0xe9,0xcb,
    0x54,0x7b,0x94,0x32,0xa6,0xc2,0x23,0x3d,0xee,0x4c,0x95,0x0b,0x42,0xfa,0xc3,0x4e,
    0x08,0x2e,0xa1,0x66,0x28,0xd9,0x24,0xb2,0x76,0x5b,0xa2,0x49,0x6d,0x8b,0xd1,0x25,
    0x72,0xf8,0xf6,0x64,0x86,0x68,0x98,0x16,0xd4,0xa4,0x5c,0xcc,0x5d,0x65,0xb6,0x92,
    0x6c,0x70,0x48,0x50,0xfd,0xed,0xb9,0xda,0x5e,0x15,0x46,0x57,0xa7,0x8d,0x9d,0x84,
    0x90,0xd8,0xab,0x00,0x8c,0xbc,0xd3,0x0a,0xf7,0xe4,0x58,0x05,0xb8,0xb3,0x45,0x06,
    0xd0,0x2c,0x1e,0x8f,0xca,0x3f,0x0f,0x02,0xc1,0xaf,0xbd,0x03,0x01,0x13,0x8a,0x6b,
    0x3a,0x91,0x11,0x41,0x4f,0x67,0xdc,0xea,0x97,0xf2,0xcf,0xce,0xf0,0xb4,0xe6,0x73,
    0x96,0xac,0x74,0x22,0xe7,0xad,0x35,0x85,0xe2,0xf9,0x37,0xe8,0x1c,0x75,0xdf,0x6e,
    0x47,0xf1,0x1a,0x71,0x1d,0x29,0xc5,0x89,0x6f,0xb7,0x62,0x0e,0xaa,0x18,0xbe,0x1b,
    0xfc,0x56,0x3e,0x4b,0xc6,0xd2,0x79,0x20,0x9a,0xdb,0xc0,0xfe,0x78,0xcd,0x5a,0xf4,
    0x1f,0xdd,0xa8,0x33,0x88,0x07,0xc7,0x31,0xb1,0x12,0x10,0x59,0x27,0x80,0xec,0x5f,
    0x60,0x51,0x7f,0xa9,0x19,0xb5,0x4a,0x0d,0x2d,0xe5,0x7a,0x9f,0x93,0xc9,0x9c,0xef,
    0xa0,0xe0,0x3b,0x4d,0xae,0x2a,0xf5,0xb0,0xc8,0xeb,0xbb,0x3c,0x83,0x53,0x99,0x61,
    0x17,0x2b,0x04,0x7e,0xba,0x77,0xd6,0x26,0xe1,0x69,0x14,0x63,0x55,0x21,0x0c,0x7d
};
static const uint8_t Rcon[11] = { 0x00,0x01,0x02,0x04,0x08,0x10,0x20,0x40,0x80,0x1B,0x36 };

static uint8_t xtime(uint8_t x){ return (x<<1)^((x>>7)*0x1b); }
static uint8_t Multiply(uint8_t x,uint8_t y){ uint8_t r=0; while(y){ if(y&1) r^=x; x=xtime(x); y>>=1; } return r; }
static void SubBytes(uint8_t s[4][4]) { for(int i=0;i<4;i++)for(int j=0;j<4;j++) s[i][j]=sbox[s[i][j]]; }
static void InvSubBytes(uint8_t s[4][4]) { for(int i=0;i<4;i++)for(int j=0;j<4;j++) s[i][j]=inv_sbox[s[i][j]]; }
static void ShiftRows(uint8_t s[4][4]) {
    uint8_t t;
    t=s[1][0]; s[1][0]=s[1][1]; s[1][1]=s[1][2]; s[1][2]=s[1][3]; s[1][3]=t;
    t=s[2][0]; s[2][0]=s[2][2]; s[2][2]=t;           t=s[2][1]; s[2][1]=s[2][3]; s[2][3]=t;
    t=s[3][3]; s[3][3]=s[3][2]; s[3][2]=s[3][1]; s[3][1]=s[3][0]; s[3][0]=t;
}
static void InvShiftRows(uint8_t s[4][4]) {
    uint8_t t;
    t=s[1][3]; s[1][3]=s[1][2]; s[1][2]=s[1][1]; s[1][1]=s[1][0]; s[1][0]=t;
    t=s[2][0]; s[2][0]=s[2][2]; s[2][2]=t;           t=s[2][1]; s[2][1]=s[2][3]; s[2][3]=t;
    t=s[3][0]; s[3][0]=s[3][1]; s[3][1]=s[3][2]; s[3][2]=s[3][3]; s[3][3]=t;
}
static void MixColumns(uint8_t s[4][4]) {
    for(int i=0;i<4;i++){
        uint8_t a=s[0][i], b=s[1][i], c=s[2][i], d=s[3][i];
        s[0][i]=Multiply(a,2)^Multiply(b,3)^c^d;
        s[1][i]=a^Multiply(b,2)^Multiply(c,3)^d;
        s[2][i]=a^b^Multiply(c,2)^Multiply(d,3);
        s[3][i]=Multiply(a,3)^b^c^Multiply(d,2);
    }
}
static void InvMixColumns(uint8_t s[4][4]) {
    for(int i=0;i<4;i++){
        uint8_t a=s[0][i], b=s[1][i], c=s[2][i], d=s[3][i];
        s[0][i]=Multiply(a,0x0e)^Multiply(b,0x0b)^Multiply(c,0x0d)^Multiply(d,0x09);
        s[1][i]=Multiply(a,0x09)^Multiply(b,0x0e)^Multiply(c,0x0b)^Multiply(d,0x0d);
        s[2][i]=Multiply(a,0x0d)^Multiply(b,0x09)^Multiply(c,0x0e)^Multiply(d,0x0b);
        s[3][i]=Multiply(a,0x0b)^Multiply(b,0x0d)^Multiply(c,0x09)^Multiply(d,0x0e);
    }
}
static void AddRoundKey(uint8_t s[4][4], uint8_t *rk){
    for(int i=0;i<4;i++)for(int j=0;j<4;j++) s[j][i]^=rk[i*4+j];
}
static void KeyExpansion(uint8_t key[16], uint8_t *RoundKey){
    memcpy(RoundKey, key, 16);
    int bytesGenerated=16, rconIteration=1;
    uint8_t tmp[4];
    while(bytesGenerated < 176){
        for(int i=0;i<4;i++) tmp[i]=RoundKey[bytesGenerated-4+i];
        if(bytesGenerated%16==0){
            uint8_t t=tmp[0];
            tmp[0]=tmp[1]; tmp[1]=tmp[2]; tmp[2]=tmp[3]; tmp[3]=t;
            for(int i=0;i<4;i++) tmp[i]=sbox[tmp[i]];
            tmp[0]^=Rcon[rconIteration++];
        }
        for(int i=0;i<4;i++){
            RoundKey[bytesGenerated] = RoundKey[bytesGenerated-16] ^ tmp[i];
            bytesGenerated++;
        }
    }
}
static void Cipher(uint8_t in[16], uint8_t out[16], uint8_t *RoundKey){
    uint8_t state[4][4];
    for(int i=0;i<4;i++) for(int j=0;j<4;j++) state[j][i]=in[i*4+j];
    AddRoundKey(state, RoundKey);
    for(int round=1;round<10;round++){
        SubBytes(state); ShiftRows(state); MixColumns(state);
        AddRoundKey(state, RoundKey + 16*round);
    }
    SubBytes(state); ShiftRows(state);
    AddRoundKey(state, RoundKey + 160);
    for(int i=0;i<4;i++) for(int j=0;j<4;j++) out[i*4+j]=state[j][i];
}
static void InvCipher(uint8_t in[16], uint8_t out[16], uint8_t *RoundKey){
    uint8_t state[4][4];
    for(int i=0;i<4;i++) for(int j=0;j<4;j++) state[j][i]=in[i*4+j];
    AddRoundKey(state, RoundKey + 160);
    for(int round=9;round>0;round--){
        InvShiftRows(state); InvSubBytes(state);
        AddRoundKey(state, RoundKey + 16*round);
        InvMixColumns(state);
    }
    InvShiftRows(state); InvSubBytes(state);
    AddRoundKey(state, RoundKey);
    for(int i=0;i<4;i++) for(int j=0;j<4;j++) out[i*4+j]=state[j][i];
}
static void do_aes(const char *infile, const char *keyfile, const char *outfile, int mode){
    FILE *kf=fopen(keyfile,"rb"), *inf=fopen(infile, mode==0?"rb":"rb"), *outf=fopen(outfile,mode==0?"wb":"wb");
    if(!kf||!inf||!outf){ perror("AES file"); exit(1); }
    uint8_t key[16], RoundKey[176], iv[16];
    if(fread(key,1,16,kf)!=16) exit(1);
    fclose(kf);
    KeyExpansion(key, RoundKey);
    if(mode==0){
        srand(time(NULL));
        for(int i=0;i<16;i++) iv[i]=rand()&0xff;
        fwrite(iv,1,16,outf);
        uint8_t buf[16], outb[16]; size_t r;
        while((r=fread(buf,1,16,inf))==16){
            for(int i=0;i<16;i++) buf[i]^=iv[i];
            Cipher(buf,outb,RoundKey);
            fwrite(outb,1,16,outf);
            memcpy(iv,outb,16);
        }
        uint8_t pad=16-r;
        for(size_t i=r;i<16;i++) buf[i]=pad;
        for(int i=0;i<16;i++) buf[i]^=iv[i];
        Cipher(buf,outb,RoundKey);
        fwrite(outb,1,16,outf);
    } else {
        fread(iv,1,16,inf);
        uint8_t prev[16], curr[16], plain[16], tmp[16];
        fread(prev,1,16,inf);
        while(1){
            size_t r=fread(curr,1,16,inf);
            InvCipher(prev,tmp,RoundKey);
            for(int i=0;i<16;i++) plain[i]=tmp[i]^iv[i];
            if(r<16){
                uint8_t pad=plain[15];
                fwrite(plain,1,16-pad,outf);
                break;
            } else {
                fwrite(plain,1,16,outf);
                memcpy(iv,prev,16);
                memcpy(prev,curr,16);
            }
        }
    }
    fclose(inf); fclose(outf);
}

static void tea_encrypt(uint32_t v[2], uint32_t const k[4]) {
    uint32_t v0=v[0], v1=v[1], sum=0, delta=0x9e3779b9;
    for(int i=0;i<32;i++){
        sum+=delta;
        v0+=((v1<<4)+k[0])^(v1+sum)^((v1>>5)+k[1]);
        v1+=((v0<<4)+k[2])^(v0+sum)^((v0>>5)+k[3]);
    }
    v[0]=v0; v[1]=v1;
}
static void do_tea(const char *infile, const char *keyfile, const char *outfile){
    FILE *fin=fopen(infile,"rb"), *fk=fopen(keyfile,"rb"), *fo=fopen(outfile,"wb");
    if(!fin||!fk||!fo){ perror("TEA file"); exit(1); }
    uint32_t k[4]; if(fread(k,sizeof*k,4,fk)!=4) exit(1); fclose(fk);
    uint32_t nonce=0, ctr=0;
    unsigned char inb[8], outb[8];
    size_t n;
    while((n=fread(inb,1,8,fin))>0){
        uint32_t block[2] = { nonce, ctr++ };
        tea_encrypt(block,k);
        uint64_t ks = ((uint64_t)block[0]<<32)|block[1];
        for(size_t i=0;i<n;i++) outb[i]=inb[i]^((unsigned char*)&ks)[i];
        fwrite(outb,1,n,fo);
    }
    fclose(fin); fclose(fo);
}

#define RSA_KEYBITS 1024
static void rsa_encrypt(const char *infile, const char *keyfile, const char *outfile){
    FILE *kf=fopen(keyfile,"rb"), *inf=fopen(infile,"rb"), *outf=fopen(outfile,"wb");
    if(!kf||!inf||!outf){ perror("RSA file"); exit(1); }
    mpz_t n,e,m,c; mpz_inits(n,e,m,c,NULL);
    gmp_fscanf(kf,"%Zx\n%Zx\n",&n,&e); fclose(kf);
    size_t bs=(mpz_sizeinbase(n,2)-1)/8;
    unsigned char *buf=malloc(bs);
    size_t len;
    while((len=fread(buf,1,bs,inf))>0){
        mpz_import(m,len,1,1,0,0,buf);
        mpz_powm(c,m,e,n);
        mpz_out_raw(outf,c);
    }
    free(buf); fclose(inf); fclose(outf);
    mpz_clears(n,e,m,c,NULL);
}
static void rsa_decrypt(const char *infile, const char *keyfile, const char *outfile){
    FILE *kf=fopen(keyfile,"rb"), *inf=fopen(infile,"rb"), *outf=fopen(outfile,"wb");
    if(!kf||!inf||!outf){ perror("RSA file"); exit(1); }
    mpz_t n,e,d,m,c; mpz_inits(n,e,d,m,c,NULL);
    gmp_fscanf(kf,"%Zx\n%Zx\n%Zx\n",&n,&e,&d); fclose(kf);
    size_t bs=(mpz_sizeinbase(n,2)-1)/8;
    unsigned char *buf=malloc(bs);
    while(mpz_inp_raw(c,inf)!=0){
        mpz_powm(m,c,d,n);
        size_t len=(mpz_sizeinbase(m,2)+7)/8;
        memset(buf,0,bs);
        mpz_export(buf,&len,1,1,0,0,m);
        fwrite(buf,1,len,outf);
    }
    free(buf); fclose(inf); fclose(outf);
    mpz_clears(n,e,d,m,c,NULL);
}

int main(int argc, char **argv) {
    char *alg=NULL, *infile=NULL, *keyfile=NULL, *outfile=NULL;
    int mode=-1;
    int opt;
    while((opt=getopt(argc,argv,"a:e:d:k:o:"))!=-1){
        switch(opt){
            case 'a': alg = optarg; break;
            case 'e': mode = 0; infile = optarg; break;
            case 'd': mode = 1; infile = optarg; break;
            case 'k': keyfile = optarg; break;
            case 'o': outfile = optarg; break;
            default: fprintf(stderr,"Usage: ./crypt_app -a (aes|tea|rsa) -e|-d infile -k keyfile -o outfile\n"); exit(1);
        }
    }
    if(!alg || mode<0 || !infile || !keyfile || !outfile){
        fprintf(stderr,"Usage: ./crypt_app -a (aes|tea|rsa) -e|-d infile -k keyfile -o outfile\n");
        return 1;
    }
    if(strcmp(alg,"aes")==0){
        do_aes(infile,keyfile,outfile,mode);
    } else if(strcmp(alg,"tea")==0){
        if(mode!=0 && mode!=1) exit(1);
        do_tea(infile,keyfile,outfile);
    } else if(strcmp(alg,"rsa")==0){
        if(mode==0) rsa_encrypt(infile,keyfile,outfile);
        else rsa_decrypt(infile,keyfile,outfile);
    } else {
        fprintf(stderr,"Unknown algorithm '%s'\n",alg);
        return 1;
    }
    return 0;
}
