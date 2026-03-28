#include<stdio.h>
#include<stdlib.h>
#include<math.h>

#define PI 3.14
//setting
#define GRAPH_CACHE_SIZE 25
#define Depth 10
#define VertexNum 400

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

void normalize(float* ix,float* iy,float* iz,float* ox,float* oy,float* oz){
    float ilong = sqrt(ix * ix + iy * iy + iz * iz);
    *ox = ix / ilong / ilong;
    *oy = iy / ilong / ilong;
    *oz = iz / ilong / ilong;
}

void rotateVertex(float Vertexs[],int VertexIndex,float theta){
	float x = Vertexs[VertexIndex*3];
	float y = Vertexs[VertexIndex*3+1];
	float z = Vertexs[VertexIndex*3+2];	
	float nx = x*cos(theta)-z*sin(theta);
	float nz = z*cos(theta)+x*sin(theta);
	Vertexs[VertexIndex*3] = nx;
	Vertexs[VertexIndex*3+2] = nz;
}

//參數式
void outVertex(float to[],int num,int R,int r){
    //num代表要輸出的數量
    //to為輸出的點
    float step = 2*PI/floor(sqrt(num));
    int intput_pos = 0;
    for(float i=0;i<2*PI;i+=step){
	    for(float j=0;j<2*PI;j+=step){
		to[intput_pos  ] = (R+r*cos(j))*cos(i);
		to[intput_pos+2] = r*sin(j);
		to[intput_pos+1] = (R+r*cos(j))*sin(i);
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
        float ShapeVertex[VertexNum*3];

        outVertex(ShapeVertex,VertexNum,8,2);
	
	float step = 0.05;
	while(1)
	for(float r=0;r<2*PI;r+=step){
		float newVertexs[VertexNum*3];
		int graph_cache[GRAPH_CACHE_SIZE][GRAPH_CACHE_SIZE];
		float zbuffer[GRAPH_CACHE_SIZE][GRAPH_CACHE_SIZE];
		for(int i=0;i<GRAPH_CACHE_SIZE;i++)
			for(int j=0;j<GRAPH_CACHE_SIZE;j++){
				zbuffer[i][j] = 1000;
				graph_cache[i][j] = 0;
			}
		for(int i=0;i<VertexNum*3;i++)
			newVertexs[i] = ShapeVertex[i];
		for(int i=0;i<VertexNum;i+=1)
			 rotateVertex(newVertexs,i,r);
		drawToGraphCache(graph_cache,newVertexs,VertexNum,zbuffer);
		system("cls");
		printGraphCache(graph_cache);
		printf("graph_cache:%d step:%f\n",graph_cache,step);
	}
        //printf("Frame:%d\n",i);
        //system("cls");
    //}
}
