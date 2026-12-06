#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

typedef struct { unsigned char b[4], p, bi, dir; int parent; } Node;
static unsigned char floorc[96], goal[96], xs[96];
static short nb[96][4];
static Node *nodes;
static int nnode=0, cap=1000000;
static uint64_t *hash;
static unsigned char reachc[96];
static int q[96];

static int reachable(unsigned char p,const unsigned char b[4],unsigned char *seen){
  memset(seen,0,96);int h=0,t=0,minp=p;seen[p]=1;q[t++]=p;
  while(h<t){int a=q[h++];if(a<minp)minp=a;for(int d=0;d<4;d++){int z=nb[a][d],occ=0;if(z<0||seen[z])continue;for(int k=0;k<4;k++)if(b[k]==z){occ=1;break;}if(!occ){seen[z]=1;q[t++]=z;}}}
  return minp;
}
static uint64_t keyof(const unsigned char b[4],int p){uint64_t k=(uint64_t)p;for(int i=0;i<4;i++)k|=(uint64_t)b[i]<<(7*(i+1));return k;}
static uint64_t mix(uint64_t x){x^=x>>30;x*=0xbf58476d1ce4e5b9ULL;x^=x>>27;x*=0x94d049bb133111ebULL;x^=x>>31;return x;}
static int addstate(const unsigned char b[4],int p,int parent,int bi,int dir){
  int canon=reachable((unsigned char)p,b,reachc);uint64_t key=keyof(b,canon);size_t mask=(1u<<22)-1,slot=(size_t)mix(key)&mask;
  while(hash[slot]!=UINT64_MAX){if(hash[slot]==key)return -1;slot=(slot+1)&mask;}
  if(nnode>=cap){fprintf(stderr,"node cap\n");exit(2);}int id=nnode++;memcpy(nodes[id].b,b,4);nodes[id].p=p;nodes[id].parent=parent;nodes[id].bi=bi;nodes[id].dir=dir;hash[slot]=key;return id;
}
static int iswin(const unsigned char b[4]){for(int i=0;i<4;i++)if(!goal[b[i]])return 0;return xs[b[0]]<xs[b[1]]&&xs[b[1]]<xs[b[2]]&&xs[b[2]]<xs[b[3]];}
int main(int argc,char **argv){
 const char *file=argc>1?argv[1]:"yeti_recovered";FILE *in=fopen(file,"rb");if(!in){perror(file);return 2;}
 if(fseek(in,0x965176,SEEK_SET)){perror("seek");return 2;}unsigned char enc[76*28];if(fread(enc,1,sizeof(enc),in)!=sizeof(enc)){fprintf(stderr,"could not read embedded map\n");return 2;}fclose(in);
 char map[28][76];for(int y=0;y<28;y++)for(int x=0;x<76;x++)map[y][x]=(char)(enc[y*76+x]^((11*x+29*y+55)&255));
 unsigned char b[4];int p=-1,have[4]={0};
 for(int y=0;y<8;y++)for(int x=0;x<12;x++){int i=12*y+x;char c=map[y+4][x+32];floorc[i]=(c!='#');xs[i]=x+32;if(c=='B'||c=='C'||c=='D'||c=='F'||c=='G'||c=='H'||c=='I'||c=='J')goal[i]=1;if(c=='@')p=i;if(c>='a'&&c<='d'){int k=c-'a';b[k]=i;have[k]=1;}}
 for(int k=0;k<4;k++)if(!have[k]){fprintf(stderr,"missing crate %c\n",'A'+k);return 2;}if(p<0){fprintf(stderr,"missing player\n");return 2;}
 for(int i=0;i<96;i++)for(int d=0;d<4;d++){int x=i%12,y=i/12,nx=x+(d==1?-1:d==3?1:0),ny=y+(d==0?-1:d==2?1:0);nb[i][d]=(nx<0||nx>=12||ny<0||ny>=8||!floorc[ny*12+nx])?-1:ny*12+nx;}
 nodes=calloc(cap,sizeof(Node));hash=malloc(((size_t)1<<22)*sizeof(uint64_t));for(size_t i=0;i<((size_t)1<<22);i++)hash[i]=UINT64_MAX;
 addstate(b,p,-1,-1,-1);
 const char *dn="ULDR";int found=-1;
 for(int idx=0;idx<nnode;idx++){
   Node cur=nodes[idx];if(iswin(cur.b)){found=idx;break;}
   unsigned char parentreach[96];reachable(cur.p,cur.b,parentreach);
   for(int k=0;k<4;k++)for(int d=0;d<4;d++){int pos=cur.b[k],behind=nb[pos][(d+2)%4],dst=nb[pos][d];if(behind<0||!parentreach[behind]||dst<0)continue;int occ=0;for(int j=0;j<4;j++)if(cur.b[j]==dst){occ=1;break;}if(occ)continue;unsigned char bs[4];memcpy(bs,cur.b,4);bs[k]=dst;addstate(bs,pos,idx,k,d);}
 }
 fprintf(stderr,"visited %d\n",nnode);if(found<0){puts("NO SOLUTION");return 1;}
 Node n=nodes[found];char top[4],bottom[6];int tx[]={34,35,36},bx[]={38,39,40,41,42};
 for(int j=0;j<3;j++){top[j]=map[6][tx[j]];for(int k=0;k<4;k++)if(n.b[k]==(2*12+tx[j]-32))top[j]='A'+k;}top[3]=0;
 for(int j=0;j<5;j++){bottom[j]=map[6][bx[j]];for(int k=0;k<4;k++)if(n.b[k]==(2*12+bx[j]-32))bottom[j]='A'+k;}bottom[5]=0;
 printf("Final crates: A=%d, B=%d, C=%d, D=%d (x positions)\n",xs[n.b[0]],xs[n.b[1]],xs[n.b[2]],xs[n.b[3]]);
 printf("Board rows: %s / %s\nCODE: %s-%s\n",top,bottom,top,bottom);
}
