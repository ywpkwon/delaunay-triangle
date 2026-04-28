//
//  main.cpp
//  OpenGltemp
//
//  Created by Youngwook Paul Kwon on 2/20/12.
//  Copyright (c) 2012 __MyCompanyName__. All rights reserved.
//

#ifdef __APPLE__
#include <GLUT/glut.h>
#include <objc/objc.h>
#include <objc/runtime.h>
#include <objc/message.h>
#else
#include <GL/glut.h>
#endif
#include <math.h>
#include <iostream>
#include <vector>
#include <assert.h>
#include "BBCK.h"
#include "LinearAl.h"

#define PI      3.141592
#define VRADIUS 0.006f
#define MESHWIDTH 2
#define VERTEXSIZE 3
#define MOVEOFFSET 20
#define WIDTH 800
#define HEIGHT 600

using namespace std;

Triangle special;
Ring links;
vector<int> Randoms;

bool	bPrint = true;
bool	bNumbering = false;
bool	bDrawCircumcircle = false;
bool	bRandomInsertion = false;
bool	bAutoGeneration = true;
bool	bDrawMode = true;

GLfloat Trans_x = 0;
GLfloat Trans_y = 0;
GLfloat ScreenScale = 1;
GLfloat Scale = 1;
GLfloat OrthoWidth = 1;
GLfloat	OrthoHeight = 1;
GLfloat WindowWidth = WIDTH;
GLfloat WindowHeight = HEIGHT;
FILE	*file_write = NULL;

void initGL();
void display();
void reshape(GLsizei w,GLsizei h);
void MouseFunc( int button, int state, int x, int y);
void KeyboardFunc(unsigned char key, int x, int y);
void SpecialKeyDown(int key, int x, int y);
void DrawCircle(Vertex c, double r);
void DrawVertex(Vertex v, int n);
void DrawTriangle(int v1, int v2, int v3);
void DrawTriangle(Vertex v1, Vertex v2, Vertex v3);
void DrawSTriangle(int v, int w, int x);
void DrawCircumcircle(Vertex v1, Vertex v2, Vertex v3);
void RandomGeneration();
bool read_vertices(char *filename);
bool IncreaseInsertion();
Triangle CompareIt(int v, int w, int t);
void DigCavity(int u, int v, int w);
Triangle FindEnclose(int t);
void InsertVertex(int u, int v, int w, int x);
void UpdateBBCK(int u);	

void DrawVertex(Vertex v, int n)
{	
    glPointSize(VERTEXSIZE);
    glBegin(GL_POINTS);
    glColor4f(0.8, 0.8, 0, 0.8);
    glVertex2f(v.x, v.y);     
	glEnd();
	
	if (bNumbering)		// vertex number printing
	{
		char scoreArr[5];
		sprintf(scoreArr, "%d", n+1	);
		
		glColor3f(1.0, 1.0, 0.0);
		glRasterPos3f(v.x, v.y+20/ScreenScale/Scale, 0);
		for (const char* c=scoreArr; *c != '\0'; c++)	glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12, *c); // Updates the position
	}
}

void DrawCircle(Vertex c, double r)
{
	glLineWidth(0.5);
	glColor4f(1.0, 1.0, 1.0, 0.4);
    glBegin(GL_LINE_LOOP);
    for(int i = 0; i < 100; i++) 
    { 
        double angle = i*2*M_PI/100; 
        glVertex2f(c.x + (cos(angle) * r), c.y + (sin(angle) * r)); 
    } 
    glEnd();
}

double mat[2][2];

void DrawCircumcircle(Vertex v1, Vertex v2, Vertex v3)
{
	double m1 = (v2.y-v1.y != 0)? -(v2.x-v1.x)/(v2.y-v1.y) : 10*10e10;
	double m2 = (v3.y-v1.y != 0)? -(v3.x-v1.x)/(v3.y-v1.y) : 10*10e10;
	double b1 = -m1*(v1.x+v2.x)/2 + (v1.y+v2.y)/2;
	double b2 = -m2*(v1.x+v3.x)/2 + (v1.y+v3.y)/2;
	
	mat[0][0] = m1; mat[0][1] = -1; mat[1][0] = m2; mat[1][1] = -1;
	Vertex c;
	invert();
	c.x = - (mat[0][0] * b1 + mat[0][1] * b2);
	c.y = - (mat[1][0] * b1 + mat[1][1] * b2);
	
	double r = (c.x - v1.x) * (c.x - v1.x) + (c.y - v1.y) * (c.y - v1.y);
	r = sqrt(r);
	
	DrawCircle(c, r);
}

void DrawTriangle(Vertex v1, Vertex v2, Vertex v3)
{
    glLineWidth(MESHWIDTH);
    glBegin(GL_LINE_STRIP);
    glColor4f(1.0, 0.0, 0.0, 0.7); glVertex2f(v1.x, v1.y);   // v1
    glColor4f(0.0, 1.0, 0.0, 0.7); glVertex2f(v2.x, v2.y);   // v2
    glColor4f(0.0, 0.0, 1.0, 0.7); glVertex2f(v3.x, v3.y);   // v3
    glColor4f(1.0, 0.0, 0.0, 0.7); glVertex2f(v1.x, v1.y);   // v1
    glEnd();
	
	if (bDrawCircumcircle)
	{
		DrawCircumcircle(v1, v2, v3);
	}
}

void DrawSTriangle(int v, int w, int x)
{
	Vertex v1 = GetVertex(v);
	Vertex v2 = GetVertex(w);
	Vertex v3 = GetVertex(x);
	
	glBegin(GL_TRIANGLES);                      // Drawing Using Triangles
	glVertex2f(v1.x, v1.y);
	glVertex2f(v2.x, v2.y);
	glVertex2f(v3.x, v3.y);
	glEnd();
	glFinish();
	for(int idle=0; idle<100000000; idle++)	 ;
}


void DrawTriangle(int v, int w, int x)
{
    if (v==0 || w==0 || x==0) return;
    DrawTriangle(GetVertex(v), GetVertex(w), GetVertex(x));
}

Triangle CompareIt(int v, int w, int t)
{
	Triangle found;
	
	// inequality is important;
	// In other words, if a new point is exactly on the line of triangle, then let's see the triangle encloses the new point.
	
	int x;
	double ccw;
	bool bfound = false;
	
	while (!bfound) {
		
		x = Adjacent(v, w);
		ccw = Orient2D(v, w, t);
		
		// same vertex test
		if (ccw==0 && x != 0)
		{
			if (Orient2D(v, x, t)==0)
			{
				bfound = true;
				found.p1 = -1; found.p2=-1; found.p3=x;
				return found;
			}
			else if (Orient2D(x, w, t)==0)
			{
				bfound = true;
				found.p1 = -1; found.p2=-1; found.p3=x;
				return found;
			}
		}
		
		if (ccw>=0)
		{
			if (x==0) {			// 
				if (ccw > 0)	// this triangle
				{
					bfound = true;
					found.p1 = v; found.p2=w; found.p3=x;
					special = found;
				}
				else {
					swap(v, w);
					continue;
					//return CompareIt(w, v, t);
				}
			}
			else 
			{
				if (Orient2D(v, x, t)>=0)
				{
					w = x;
					continue;
					//return CompareIt(v, x, t);
				}
				else if (Orient2D(x, w, t)>=0)
				{
					v = x;
					continue;
					//return CompareIt(x, w, t);
				}
				else 
				{
					bfound = true;
					found.p1 = v; found.p2=w; found.p3=x;
					special = found;
				}
			}
		}
		else
		{
			swap(v, w);
			//return CompareIt(w, v, t);
		}
	}
		
	return found;
}

//finding try
Triangle FindEnclose(int t)
{
    Triangle found;
	
	int v, w;
	EleRing ring;
	do{
		v = rand() % ((int)BBCK.size()-1);
		ring = BBCK.at(v);
	} while (v==0 || ring.size()==0);
	
	do {
		w = ring.at(rand() % ring.size());
	} while (w==0);
	
	// random edge vw
	found = CompareIt(v,w,t);
	
    return found;
}

int Adjacent(int v, int w)
{
    int x = -1;
    EleRing r = BBCK.at(v);
	int pos = r.find(w);
	
	assert(pos>=0);
	x=r.at(++pos);
    return x; 
}

/*** new u, edge vw, opposite opp ***/
void DigCavity(int u, int v, int w)
{
	int opp = Adjacent(w, v);
	
	// Even if opp is 0, it's ok. Incircle can make it.
	if (InCircle(u, v, w, opp)>0) 
	{
		DigCavity(u, v, opp);
		DigCavity(u, opp, w);
	}
	else
	{
		links.push_back(v);
	}
}

/*** Insert u to vwx ***/
void InsertVertex(int u, int v, int w, int x)
{	
	if (IsOntheLine(u, v, w)) {
		int opp = Adjacent(w, v);
		DigCavity(u, v, opp);
		DigCavity(u, opp, w);
	}
	else {
		DigCavity(u, v, w);	
	}
	
	if (IsOntheLine(u, w, x)) {
		int opp = Adjacent(x, w);
		DigCavity(u, w, opp);
		DigCavity(u, opp, x);
	}
	else {
		DigCavity(u, w, x);
	}
	
	if (IsOntheLine(u, x, v)) {
		int opp = Adjacent(v, x);
		DigCavity(u, x, opp);
		DigCavity(u, opp, v);
	}
	else {
		DigCavity(u, x, v);
	}
	
	/*if (u==7 && bPrint)
	{
		printf("--- link of %d: ", u);
		for (int i=0; i<links.size(); i++) printf("%d, ", links.at(i));
		printf("\n");
	}*/
	
	EleRing newRing(links);
	BBCK.at(u) = newRing;
	
	for (int i=0; i<links.size(); i++)
	{
		int next = i+1;
		int previous = i-1;
		
		if (next == links.size()) next = 0;
		if (previous == -1) previous = (int)links.size()-1;
		
		EleRing r = BBCK.at(links.at(i));
		r.insert(links.at(next), u, links.at(previous));
		BBCK.at(links.at(i)) = r;
	}
}

void UpdateBBCK(int u)
{	
	links.clear();
    Triangle tri = FindEnclose(u);
	
	if (tri.p1==-1){
		fprintf(file_write, "vetex %d is ignored. it cannot be differentiated with %d.\n", u, tri.p3);
		return;
	}
	
	Vertex new_v = GetVertex(u);	
	Vertex a = GetVertex(tri.p1);
	Vertex b = GetVertex(tri.p2);
	Vertex c = GetVertex(tri.p3);

	// if same vertex already exists, ignore this point. leave BBCK(u) empty. do not delete it.
	if (new_v == a || new_v == b || new_v == c){
		fprintf(file_write, "vetex %d is ignored. identical one.\n", u);
		return;
	}

    InsertVertex(u, tri.p1, tri.p2, tri.p3);
	//PrintBBCK(BBCK);
}

void MouseFunc(int button, int state, int x, int y)
{
	if (button == GLUT_LEFT_BUTTON && state == GLUT_DOWN) {
		
		if (bDrawMode)
		{
			Vertex in(2*x - WindowWidth, -(2*y - WindowHeight));
			Vertices.push_back(in);
			
			if (Vertices.size()>2) {
				if (!bIsBBCKinitialized) BBCK_initialize();
				if (bIsBBCKinitialized) IncreaseInsertion();
			}
		}
	}
	glutPostRedisplay();
    
    return;
}

bool IncreaseInsertion()
{
	if (BBCK.size()>Vertices.size()) return false;
	EleRing new_ring;
	BBCK.push_back(new_ring);
	UpdateBBCK((int)BBCK.size()-1);
	return true;
}

void KeyboardFunc(unsigned char key, int x, int y)
{
    switch(key)
    {
        case 32 : 
            exit(1); 
            break;
		case 'n' :
			bNumbering = !bNumbering;
			break;
		case 'i' :
			if (bDrawMode) return;
			if (bIsBBCKinitialized) IncreaseInsertion();
			break;
		case 'c' :
			bDrawCircumcircle = !bDrawCircumcircle;
			break;
		case 'q' :
			if (bDrawMode) return;
			Scale *= 1.2;
			break;
		case 'a' :
			if (bDrawMode) return;
			Scale /= 1.2;
			break;
    }
	glutPostRedisplay();
}

void SpecialKeyDown(int key, int x, int y)
{
	if (bDrawMode) return;
	switch(key)
	{
		case(GLUT_KEY_UP):
			Trans_y += -MOVEOFFSET;
			break;
		case(GLUT_KEY_DOWN):
			Trans_y += MOVEOFFSET;
			break;
		case(GLUT_KEY_LEFT):
			Trans_x += MOVEOFFSET;
			break;
		case(GLUT_KEY_RIGHT):
			Trans_x += -MOVEOFFSET;
			break;
	}
	glutPostRedisplay();
}

void display()
{
	static bool glInitialized = false;
	if (!glInitialized) {
		initGL();
		glInitialized = true;
#ifdef __APPLE__
		// After the first frame the window exists; make it key so keyboard
		// events land here even when launched from the terminal.
		typedef id (*id_fn)(id, SEL);
		typedef id (*id_id_fn)(id, SEL, id);
		typedef void (*void_id_fn)(id, SEL, id);
		typedef void (*void_long_fn)(id, SEL, long);
		id app = ((id_fn)objc_msgSend)((id)objc_getClass("NSApplication"),
		                                sel_registerName("sharedApplication"));
		id wins = ((id_fn)objc_msgSend)(app, sel_registerName("windows"));
		id win  = ((id_fn)objc_msgSend)(wins, sel_registerName("firstObject"));
		((void_id_fn)objc_msgSend)(win, sel_registerName("makeKeyAndOrderFront:"), nil);
		id runningApp = ((id_fn)objc_msgSend)(
			(id)objc_getClass("NSRunningApplication"),
			sel_registerName("currentApplication"));
		((void_long_fn)objc_msgSend)(runningApp,
			sel_registerName("activateWithOptions:"),
			(long)1); // NSApplicationActivateIgnoringOtherApps
#endif
	}

	glLoadIdentity();
	glTranslatef(Trans_x*Scale, Trans_y*Scale, 0);
	glScalef(ScreenScale*Scale, ScreenScale*Scale, 1);

	glPushMatrix();
    glLineWidth(MESHWIDTH);
    glClear(GL_COLOR_BUFFER_BIT);
    
    //Draw Triangulation
	int w, x;
    for (int v=1; v<BBCK.size(); v++) {
        EleRing r = BBCK.at(v);
		
        for (int j=0; j<r.size(); j++) {
            w = r.at(j);
            x = r.at(j+1);
			if (v>w || v>x) continue;
            DrawTriangle(v, w, x);
        }
    }
	
	for (int i=0; i<Vertices.size(); i++)	
		DrawVertex(Vertices.at(i), i);
	
	glPopMatrix();
	
	//////////////////
	// manual printing
	glLoadIdentity();
	
	glColor3f(1.0, 1.0, 1.0);
	char message[200];
	sprintf(message, "Press 'n' to toggle vertext numbering");		glRasterPos3f(-WindowWidth+30, -WindowHeight+30+30*3, 0);
	for (const char* c=message; *c != '\0'; c++)	glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12, *c);
	
	sprintf(message, "Press 'c' to toggle circumcircle drawing");	glRasterPos3f(-WindowWidth+30, -WindowHeight+30+30*2, 0);
	for (const char* c=message; *c != '\0'; c++)	glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12, *c);
	
	sprintf(message, "Press 'q'/'a' to zoom in/out");				glRasterPos3f(-WindowWidth+30, -WindowHeight+30+30*1, 0);
	for (const char* c=message; *c != '\0'; c++)	glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12, *c);
	
	sprintf(message, "Press the arrow keys to translate");			glRasterPos3f(-WindowWidth+30, -WindowHeight+30+30*0, 0);
	for (const char* c=message; *c != '\0'; c++)	glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12, *c);
	
    glFlush();
}

void initGL()
{
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);	// Set background (clear) color to black
    glClearDepth(1.0f);						// Set clear depth value to farthest
    glDisable(GL_DEPTH_TEST);				// Enables depth-buffer for hidden surface removal
    glShadeModel(GL_SMOOTH);				// Enable smooth shading of color (try GL_FLAT)
    glEnable(GL_BLEND); 
    glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);	
    glHint(GL_LINE_SMOOTH_HINT,GL_NICEST);
}

bool read_vertices(char *filename)
{
	char line[256];
	FILE *input_file = fopen(filename, "r");
	
	if (input_file == NULL)
	{
		return false;
	}
	
	if (input_file != NULL)
	{
		// HEADER: read # of vertices, dimension, attribute
		fgets(line, 256, input_file);
		
		int n; 
		double x, y, xmin, xmax, ymin, ymax;
		
		while(fgets(line, 80, input_file) != NULL) {
			n = atoi(strtok(line, " \t\n"));
			x = atof(strtok(NULL, " \t\n"));
			y = atof(strtok(NULL, " \t\n"));
			
			if (n==1) {
				xmin = xmax = x;
				ymin = ymax = y;
			}
			else{
				xmax = max(xmax, x); xmin = min(xmin, x);
				ymax = max(ymax, y); ymin = min(ymin, y);
			}
			Vertex new_vertex(x,y);
			Vertices.push_back(new_vertex);
		}
		fclose(input_file);
		
		double zoom = max(xmax - xmin, ymax - ymin);
		OrthoWidth = (xmax - xmin)/zoom;
		OrthoHeight = (ymax - ymin)/zoom;
			
		for (int i=0; i<Vertices.size(); i++) {
			Vertex v(Vertices.at(i).x, Vertices.at(i).y);
			v.x = v.x - (xmax + xmin)/2.0;
			v.y = v.y - (ymax + ymin)/2.0;
			v.x *= 1.9/zoom;
			v.y *= 1.9/zoom;
			Vertices.at(i) = v;
		}
	}
	
	if (Vertices.size()<3) return false;

	return true;
}

void reshape(GLsizei w,GLsizei h)
{	
	WindowWidth = w; WindowHeight = h;
	
	if (!bDrawMode)
	ScreenScale = min(WindowWidth/OrthoWidth, WindowHeight/OrthoHeight)*0.9;
	else ScreenScale = 1;
	glViewport(0,0,w,h);
	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
	glOrtho(-w, w, -h, h, -1, 1);
	glMatrixMode(GL_MODELVIEW);
}

void RandomGeneration()
{
	vector<Vertex> RandomVertices;
	
	srand((unsigned int)time(NULL));
	vector<int> candidates;
	
	for (int i=0; i<Vertices.size(); i++)
		candidates.push_back(i);
	
	while (!candidates.empty()) {
		int r = rand() % (int)candidates.size();
		
		RandomVertices.push_back(Vertices.at(candidates.at(r)));
		candidates.erase(candidates.begin()+r);
	}
	
	Vertices = RandomVertices;
}

void result_printing();
void result_printing()
{
	FILE *fp = fopen("result.txt", "r");
	char line[256];
	
	if (fp != NULL)
		while(fgets(line, 255, fp) != NULL) 
			cout << line;
	
	fclose(fp);
}

int main (int argc, char * argv[])
{ 	
	clock_t start, fileread_end, triang_end;
	double fileread_elapsed, triang_elapsed;
	bool read_done = false;
	
	file_write = fopen("result.txt", "w");
	if (!file_write) {
		printf("Failed to write in \"result.txt\"\n");
	}
	
	//
	// Read File
	//
	start = clock();
	if (argc>1) read_done = read_vertices(argv[1]);
	if (read_done) bDrawMode = false;
	if (!read_done) {
		bDrawMode = true;
		printf("No input file. Running in Draw mode. Please click points on screen.\n");
	}
	fileread_end = clock();
		
	//
	// Mode selection
	//
	int n = 2;
	while (n<argc)
	{
		if (strcmp(argv[n], "-random")==0) bRandomInsertion = true;
		else if (strcmp(argv[n], "-step")==0) bAutoGeneration = false;
		n++;
	}

	//
	// Triangulation
	//
	if (bRandomInsertion)	RandomGeneration();
	if (Vertices.size()>=3) {
		if (!BBCK_initialize()) {
			printf("Sorry. All vertices are colinear");
			return 0;
		}
		if (bAutoGeneration)	while (IncreaseInsertion()) ;
	}

	triang_end = clock();
	
	fileread_elapsed = ((double) (fileread_end - start)) / CLOCKS_PER_SEC;
	triang_elapsed = ((double) (triang_end - fileread_end)) / CLOCKS_PER_SEC;
	
	if (!bDrawMode)
	{
		if (file_write) {
			fprintf(file_write, "/-------------------------------------/\n");
			fprintf(file_write, "- total %d points are inserted\n", BBCK_realsize());
			
			fprintf(file_write, "- file read : %.5f sec.\n", fileread_elapsed);
			fprintf(file_write, "- triangulation : %.5f sec.\n", triang_elapsed);
			fprintf(file_write, "/-------------------------------------/\n");
		}
	}
	fclose(file_write);
	
	
	result_printing();
	
#ifdef __APPLE__
    // Set activation policy before glutInit creates the window, so macOS
    // treats this process as a regular GUI app rather than a background tool.
    {
        typedef id (*id_fn)(id, SEL);
        typedef void (*void_long_fn)(id, SEL, long);
        id app = ((id_fn)objc_msgSend)((id)objc_getClass("NSApplication"),
                                        sel_registerName("sharedApplication"));
        ((void_long_fn)objc_msgSend)(app,
                                     sel_registerName("setActivationPolicy:"),
                                     0L); // NSApplicationActivationPolicyRegular
    }
#endif
    glutInit(&argc, argv);
    glutInitDisplayMode (GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(WindowWidth, WindowHeight);
    glutInitWindowPosition(50,50);
    glutCreateWindow("Mesher");
	glutReshapeFunc(reshape);
    glutDisplayFunc(display);
    glutKeyboardFunc(KeyboardFunc);
	glutSpecialFunc(SpecialKeyDown);
    glutMouseFunc(MouseFunc);
    glutMainLoop();

    return 0;
}


