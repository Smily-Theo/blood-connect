#ifdef _WIN32
#define _CRT_SECURE_NO_WARNINGS
#include <winsock2.h>
#include <ws2tcpip.h>
#pragma comment(lib, "ws2_32.lib")
typedef SOCKET socket_t;
#define CLOSESOCK closesocket
#else
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <fcntl.h>
typedef int socket_t;
#define CLOSESOCK close
#endif
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define BUF 65536
#define MAX_DONORS 300
#define MAX_REQ 300

typedef struct { int id, age, available; char name[80], group[8], phone[24], city[60], last[20]; } Donor;
typedef struct { int id; char patient[80], hospital[100], group[8], units[12], date[20], status[24], contact[24], city[60]; } Request;
Donor donors[MAX_DONORS]; Request requests[MAX_REQ]; int nd=0,nr=0;

void seed(void){
 FILE *f=fopen("data/donors.dat","r");
 if(f){ while(nd<MAX_DONORS && fscanf(f,"%d|%79[^|]|%d|%7[^|]|%23[^|]|%59[^|]|%19[^|]|%d\n",&donors[nd].id,donors[nd].name,&donors[nd].age,donors[nd].group,donors[nd].phone,donors[nd].city,donors[nd].last,&donors[nd].available)==8) nd++; fclose(f);}
 f=fopen("data/requests.dat","r");
 if(f){ while(nr<MAX_REQ && fscanf(f,"%d|%79[^|]|%99[^|]|%7[^|]|%11[^|]|%19[^|]|%23[^|]|%23[^|]|%59[^\n]\n",&requests[nr].id,requests[nr].patient,requests[nr].hospital,requests[nr].group,requests[nr].units,requests[nr].date,requests[nr].status,requests[nr].contact,requests[nr].city)==9) nr++; fclose(f);}
}
void save(void){
 FILE*f=fopen("data/donors.dat","w"); if(f){for(int i=0;i<nd;i++)fprintf(f,"%d|%s|%d|%s|%s|%s|%s|%d\n",donors[i].id,donors[i].name,donors[i].age,donors[i].group,donors[i].phone,donors[i].city,donors[i].last,donors[i].available);fclose(f);}
 f=fopen("data/requests.dat","w"); if(f){for(int i=0;i<nr;i++)fprintf(f,"%d|%s|%s|%s|%s|%s|%s|%s|%s\n",requests[i].id,requests[i].patient,requests[i].hospital,requests[i].group,requests[i].units,requests[i].date,requests[i].status,requests[i].contact,requests[i].city);fclose(f);}
}
void jsonstr(char*out,const char*in){int j=0;for(int i=0;in[i]&&j<500;i++){if(in[i]=='"'||in[i]=='\\')out[j++]='\\';if((unsigned char)in[i]>=32)out[j++]=in[i];}out[j]=0;}
void donors_json(char*out){strcpy(out,"[");char b[1200],n[600];for(int i=0;i<nd;i++){jsonstr(n,donors[i].name);sprintf(b,"%s{\"id\":%d,\"name\":\"%s\",\"age\":%d,\"group\":\"%s\",\"phone\":\"%s\",\"city\":\"%s\",\"last\":\"%s\",\"available\":%s}",i?",":"",donors[i].id,n,donors[i].age,donors[i].group,donors[i].phone,donors[i].city,donors[i].last,donors[i].available?"true":"false");strcat(out,b);}strcat(out,"]");}
void requests_json(char*out){strcpy(out,"[");char b[1400],p[200],h[200];for(int i=0;i<nr;i++){jsonstr(p,requests[i].patient);jsonstr(h,requests[i].hospital);sprintf(b,"%s{\"id\":%d,\"patient\":\"%s\",\"hospital\":\"%s\",\"group\":\"%s\",\"units\":\"%s\",\"date\":\"%s\",\"status\":\"%s\",\"contact\":\"%s\",\"city\":\"%s\"}",i?",":"",requests[i].id,p,h,requests[i].group,requests[i].units,requests[i].date,requests[i].status,requests[i].contact,requests[i].city);strcat(out,b);}strcat(out,"]");}
char* field(char*body,const char*key,char*out,int cap){char pat[80];sprintf(pat,"\"%s\"",key);char*p=strstr(body,pat);if(!p){out[0]=0;return out;}p=strchr(p,':')+1;while(*p==' '||*p=='"')p++;int i=0;while(*p&&*p!='"'&&*p!=','&&*p!='}'&&i<cap-1){if(*p=='\\'&&p[1])p++;out[i++]=*p++;}out[i]=0;return out;}
int number(char*b,const char*k,int def){char x[40];field(b,k,x,sizeof(x));return x[0]?atoi(x):def;}
void response(socket_t c,const char*status,const char*type,const char*body){char h[256];sprintf(h,"HTTP/1.1 %s\r\nContent-Type: %s\r\nAccess-Control-Allow-Origin: *\r\nAccess-Control-Allow-Headers: Content-Type\r\nAccess-Control-Allow-Methods: GET, POST, PUT, DELETE, OPTIONS\r\nContent-Length: %zu\r\nConnection: close\r\n\r\n",status,type,strlen(body));send(c,h,(int)strlen(h),0);send(c,body,(int)strlen(body),0);}
void handle(socket_t c){
 char req[BUF];int len=recv(c,req,BUF-1,0);if(len<=0)return;req[len]=0;
 char method[12]="",path[256]="";sscanf(req,"%11s %255s",method,path);
 char*body=strstr(req,"\r\n\r\n");body=body?body+4:"";
 if(!strcmp(method,"OPTIONS")){response(c,"204 No Content","text/plain","");return;}
 if(!strcmp(path,"/api/donors")&&!strcmp(method,"GET")){char*out=calloc(1,50000);donors_json(out);response(c,"200 OK","application/json",out);free(out);return;}
 if(!strcmp(path,"/api/requests")&&!strcmp(method,"GET")){char*out=calloc(1,50000);requests_json(out);response(c,"200 OK","application/json",out);free(out);return;}
 if(!strcmp(path,"/api/donors")&&!strcmp(method,"POST")){
  if(nd>=MAX_DONORS){response(c,"400 Bad Request","application/json","{\"error\":\"Capacity reached\"}");return;}
  Donor d={0};d.id=nd?donors[nd-1].id+1:1;field(body,"name",d.name,80);d.age=number(body,"age",25);field(body,"group",d.group,8);field(body,"phone",d.phone,24);field(body,"city",d.city,60);field(body,"last",d.last,20);d.available=1;donors[nd++]=d;save();response(c,"201 Created","application/json","{\"ok\":true}");return;
 }
 if(!strncmp(path,"/api/donors/",12)&&!strcmp(method,"DELETE")){
  int id=atoi(path+12),found=0;for(int i=0;i<nd;i++)if(donors[i].id==id){for(int j=i;j<nd-1;j++)donors[j]=donors[j+1];nd--;found=1;break;}save();response(c,found?"200 OK":"404 Not Found","application/json",found?"{\"ok\":true}":"{\"error\":\"Not found\"}");return;
 }
 if(!strcmp(path,"/api/requests")&&!strcmp(method,"POST")){
  if(nr>=MAX_REQ){response(c,"400 Bad Request","application/json","{\"error\":\"Capacity reached\"}");return;}
  Request r={0};r.id=nr?requests[nr-1].id+1:1;field(body,"patient",r.patient,80);field(body,"hospital",r.hospital,100);field(body,"group",r.group,8);field(body,"units",r.units,12);field(body,"date",r.date,20);field(body,"contact",r.contact,24);field(body,"city",r.city,60);strcpy(r.status,"Pending");requests[nr++]=r;save();response(c,"201 Created","application/json","{\"ok\":true}");return;
 }
 if(!strncmp(path,"/api/requests/",13)&&!strcmp(method,"PUT")){
  int id=atoi(path+13);for(int i=0;i<nr;i++)if(requests[i].id==id){field(body,"status",requests[i].status,24);save();response(c,"200 OK","application/json","{\"ok\":true}");return;}response(c,"404 Not Found","application/json","{\"error\":\"Not found\"}");return;
 }
 if(!strncmp(path,"/api/",5)){response(c,"404 Not Found","application/json","{\"error\":\"Not found\"}");return;}
 char file[300];if(!strcmp(path,"/"))strcpy(file,"public/index.html");else snprintf(file,sizeof(file),"public/%s",path+1);
 FILE*f=fopen(file,"rb");if(!f){response(c,"404 Not Found","text/plain","File not found");return;}
 fseek(f,0,SEEK_END);long sz=ftell(f);rewind(f);char*data=malloc(sz+1);fread(data,1,sz,f);data[sz]=0;fclose(f);
 const char*type=strstr(file,".css")?"text/css":strstr(file,".js")?"application/javascript":"text/html";response(c,"200 OK",type,data);free(data);
}
int main(void){
#ifdef _WIN32
 WSADATA w;WSAStartup(MAKEWORD(2,2),&w);
#endif
 seed();
 const char *env_port=getenv("PORT"); int port=env_port?atoi(env_port):8080;
 if(port<=0||port>65535)port=8080;
 socket_t s=socket(AF_INET,SOCK_STREAM,0);if(s<0){puts("Socket error");return 1;}
 int opt=1;setsockopt(s,SOL_SOCKET,SO_REUSEADDR,(const char*)&opt,sizeof(opt));
 struct sockaddr_in a={0};a.sin_family=AF_INET;a.sin_addr.s_addr=INADDR_ANY;a.sin_port=htons((unsigned short)port);
 if(bind(s,(struct sockaddr*)&a,sizeof(a))<0||listen(s,20)<0){puts("Could not start server. Check the assigned PORT.");return 1;}
 printf("\\n BloodConnect running on port %d\\n Press Ctrl+C to stop.\\n",port);
 while(1){socket_t c=accept(s,NULL,NULL);if(c>=0){handle(c);CLOSESOCK(c);}}
}
