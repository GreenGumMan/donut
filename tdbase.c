#include<stdio.h>
#include<stdlib.h>
#include<math.h>

#define PI 3.14
//setting
#define GRAPH_CACHE_SIZE 25
#define Depth 10

/*
 *Vertex -> VertexRotation -> ScreenPos ----------------> shade
 *                    checkVertex() == 1
 *Vertex:
 *BaseVertex -> VertexRotation 
 * 
 *VertexRotation: 
 * InputVertex + RotatingCenterVector -> OutputVertex
 *
 * */

//邊界檢查
int checkVertex(int r,int c){
    if(r >= GRAPH_CACHE_SIZE || r < 0)return 0;
    if(c >= GRAPH_CACHE_SIZE || c < 0)return 0;
    return 1;
}

//參數式
void outVertex(float to[],int num,int R,int r){
    //num代表要輸出的數量
    //to為輸出的點
    float step = 2*PI/floor(sqrt(num));
    int intput_pos = 0;
    for(float i=0;i<2*PI;i+=step){
	    for(float j=0;j<2*PI;j+=step){
		to[intput_pos  ] = (R+cos(j))*cos(i);
		to[intput_pos+2] = sin(j);
		to[intput_pos+1] = (R+cos(j))*sin(i);
		intput_pos+=3;
		//printf("i%fj%f\n",i,j);
	    }
    }
}

void drawToGraphCache(int graph_cache[GRAPH_CACHE_SIZE][GRAPH_CACHE_SIZE],
                      float vertexs[],
                      int vertex_c,
		      float zbuffer[GRAPH_CACHE_SIZE][GRAPH_CACHE_SIZE]){
    //取得中心座標
    printf("start");
    int center_r = 1+((GRAPH_CACHE_SIZE-1)/2);
    int center_c = center_r;
    //printf("[STAGE:drawToGraphCache]center in %d\n",center_c);

    for(int i=0;i<vertex_c*3;i+=3){
        int x = (int)floor(vertexs[i]);
        int y = (int)floor(vertexs[i+1]);
        //從x,y坐標系轉換成r,c坐標系
        int r = center_r+y;
        int c = center_c+x;
        //printf("[STAGE:drawToGraphCache]transformed %d %d to %d %d\n",x,y,c,r);
        //上色
        if(checkVertex(r,c)){
            if(zbuffer[r][c] > vertexs[i+2]){
		    graph_cache[r][c] = 1;
		    zbuffer[r][c] = vertexs[i+2];
	    }
        }
    }
}

void printGraphCache(int graph_cache[GRAPH_CACHE_SIZE][GRAPH_CACHE_SIZE]){
    for(int i=0;i<GRAPH_CACHE_SIZE;i++){
        for(int j=0;j<GRAPH_CACHE_SIZE;j++){
            if(graph_cache[i][j] == 1){
                printf("0 ");
            }
            else{
                printf("  ");
            }
        }
        printf("\n");
    }
}

int main(){
    //for(int i=0;i<1000;i++){
        float vertex[100000];
        int graph_cache[GRAPH_CACHE_SIZE][GRAPH_CACHE_SIZE];
	float zbuffer[GRAPH_CACHE_SIZE][GRAPH_CACHE_SIZE];
	for(int i=0;i<GRAPH_CACHE_SIZE;i++)
		for(int j=0;j<GRAPH_CACHE_SIZE;j++)
			zbuffer[i][j] = 1000;
        outVertex(vertex,625,8,6);
        drawToGraphCache(graph_cache,vertex,625,zbuffer);
        printGraphCache(graph_cache);
        //printf("Frame:%d\n",i);
        //system("cls");
    //}
}
