//
//  BBCK.h
//  OpenGltemp
//
//  Created by Youngwook Paul Kwon on 2/23/12.
//  Copyright (c) 2012 __MyCompanyName__. All rights reserved.
//

#ifndef OpenGltemp_BBCK_h
#define OpenGltemp_BBCK_h
#define EPSILON 5e-16

class Vertex
{
public:
    double x, y;
    Vertex() {x=INFINITY; y=INFINITY;}
    Vertex(double a, double b) {x=a; y=b;}
};

bool operator== (Vertex &cP1, Vertex &cP2);
bool operator== (Vertex &cP1, Vertex &cP2)
{
    return (fabs(cP1.x - cP2.x)==0 && fabs(cP1.y - cP2.y) == 0);
}

class Triangle
{
public:
    int p1, p2, p3;
};

class EleRing
{
private:
	std::vector<int> m_Ring;
	int cursor(int pos);
	
public:
	int size();
	int at(int pos);
	int find(int val);	
	void insert(int v1, int v2, int v3);
	
	EleRing()
	{
		;
	}
	EleRing(std::vector<int> r)
	{
		m_Ring = r;
	}
};

int EleRing::cursor(int pos)		// in case that m_nCurrentPos is -1 or n: it should be 0 ~ (n-1)
{
	if (pos == -1) pos = (int)m_Ring.size()-1;
	if (pos == m_Ring.size()) pos = 0;
	return pos;
}

int EleRing::size()
{
	return (int)m_Ring.size();
}

int EleRing::find(int val)
{
	int pos=-1;
	for (int i=0; i<m_Ring.size(); i++) {
        if (m_Ring.at(i)==val) {
            pos = i;
            break;
        }
    }
	return pos;
}

int EleRing::at(int pos)
{
	pos = (pos + (int)m_Ring.size()) % (int)m_Ring.size();
	return m_Ring.at(pos);
}

void EleRing::insert(int val1, int val2, int val3)
{
	if (m_Ring.size()==0)
	{
		m_Ring.push_back(val1);
		m_Ring.push_back(val2);
		m_Ring.push_back(val3);
	}
	else
	{
		int pos = find(val1);
		pos = cursor(++pos);
		while (at(pos)!=val3) {
			m_Ring.erase(m_Ring.begin()+pos);
			pos = cursor(pos);
		}
		m_Ring.insert(m_Ring.begin()+pos, val2);
	}
}

//  global variables and functions
std::vector<Vertex> Vertices;
typedef std::vector<int> Ring;
std::vector<EleRing> BBCK;
bool bIsBBCKinitialized = false;

double Orient2D(int a, int b, int c);
double Orient2D(Vertex a, Vertex b, Vertex c);
double InCircle(int a, int b, int c, int d);
double Determinant44(double** mat);
Vertex GetVertex(int n);
int Adjacent(int v, int w);
bool IsOntheLine(int a, int m, int n);

bool IsBBCKinitialized();
bool IsBBCKinitialized()
{
	return bIsBBCKinitialized;
}


int BBCK_realsize();
int BBCK_realsize()
{
	int n = 0;
	for (int i=1; i<BBCK.size(); i++)	// be careful. 0 is meaningless in BBCK
	{
		if (BBCK.at(i).size() != 0) n++;
	}
	return n;
}

bool BBCK_initialize();
bool BBCK_initialize()
{	
	int niter = 0;
	while (Orient2D(Vertices.at(0), Vertices.at(1), Vertices.at(2)) == 0) {
		
		if (niter == Vertices.size()-2)	return false;	// all vertices are colinear
		
		Vertex coliner = Vertices.at(2);
		Vertices.erase(Vertices.begin()+2);
		Vertices.push_back(coliner);
		niter++;
	}
	
	if (Orient2D(Vertices.at(0), Vertices.at(1), Vertices.at(2))>0)
	{
		EleRing init0; init0.insert(3,2,1);
		EleRing init1; init1.insert(2,3,0);
		EleRing init2; init2.insert(3,1,0);
		EleRing init3; init3.insert(1,2,0);
		BBCK.push_back(init0); BBCK.push_back(init1); BBCK.push_back(init2); BBCK.push_back(init3);
	}
	else if (Orient2D(Vertices.at(0), Vertices.at(1), Vertices.at(2))<0)
	{
		EleRing init0; init0.insert(1,2,3);
		EleRing init1; init1.insert(0,3,2);
		EleRing init2; init2.insert(0,1,3);
		EleRing init3; init3.insert(0,2,1);
		BBCK.push_back(init0); BBCK.push_back(init1); BBCK.push_back(init2); BBCK.push_back(init3);
	}
	
	bIsBBCKinitialized = true;
	return true;
}


void PrintBBCK(std::vector<EleRing> target);
void PrintBBCK(std::vector<EleRing> target)
{
	std::cout << "----- BBCK ---- \n";
	for (int i=0; i<target.size(); i++) {
		
		printf(" ring %d : ",i);
        EleRing r = target.at(i);
        for (int j=0; j<r.size(); j++) {
            printf("%d, ", r.at(j));
        }
		std::cout << "\n";
    }
}

Vertex GetVertex(int n)
{
    assert(n>=0 && n<=Vertices.size());
	if (n==0) return Vertex();
    return Vertices.at(n-1);
}

double Orient2D(int a, int b, int c)
{
	assert(a!=0 && b!=0 && c!=0);
    return Orient2D(GetVertex(a), GetVertex(b), GetVertex(c));
}

double Orient2D(Vertex a, Vertex b, Vertex c)
{
	double val = (a.x-c.x)*(b.y-c.y)-(a.y-c.y)*(b.x-c.x);
	if (fabs(val)<EPSILON) val = 0;
    return val;
}

double InCircle(int a, int b, int c, int d)
{

	assert(a!=0);	// a must be always a newly inserted vertex.
	
	if (d==0) return -1;
	
	if (b==0)		// a: new v, c:solid v, d:opposite v
	{
		//return !Orient2D(d, c, a);
		return Orient2D(c, a, d);
	}
	else if (c==0)	// a: new v, b:solid v, d:opposite v
	{
		//return Orient2D(b, d, a);
		return Orient2D(a, b, d);
		 
	}
		 
	
    double mat[4][4];
    
    Vertex va = GetVertex(a);
    Vertex vb = GetVertex(b);
    Vertex vc = GetVertex(c);
    Vertex vd = GetVertex(d);
    
    mat[0][0] = va.x;
    mat[1][0] = vb.x;
    mat[2][0] = vc.x;
    mat[3][0] = vd.x;
    
    mat[0][1] = va.y;
    mat[1][1] = vb.y;
    mat[2][1] = vc.y;
    mat[3][1] = vd.y;
    
    mat[0][2] = va.x*va.x+va.y*va.y;
    mat[1][2] = vb.x*vb.x+vb.y*vb.y;
    mat[2][2] = vc.x*vc.x+vc.y*vc.y;
    mat[3][2] = vd.x*vd.x+vd.y*vd.y;
    
    mat[0][3] = 1;
    mat[1][3] = 1;
    mat[2][3] = 1;
    mat[3][3] = 1;
    
	double w, x, y, z;
    w=mat[0][0]*(mat[1][1]*(mat[2][2]*mat[3][3]-mat[2][3]*mat[3][2])-mat[1][2]*(mat[2][1]*mat[3][3]-mat[2][3]*mat[3][1])+mat[1][3]*(mat[2][1]*mat[3][2]-mat[2][2]*mat[3][1]));
    x=mat[0][1]*(mat[1][0]*(mat[2][2]*mat[3][3]-mat[2][3]*mat[3][2])-mat[1][2]*(mat[2][0]*mat[3][3]-mat[2][3]*mat[3][0])+mat[1][3]*(mat[2][0]*mat[3][2]-mat[2][2]*mat[3][0]));
    y=mat[0][2]*(mat[1][0]*(mat[2][1]*mat[3][3]-mat[2][3]*mat[3][1])-mat[1][1]*(mat[2][0]*mat[3][3]-mat[2][3]*mat[3][0])+mat[1][3]*(mat[2][0]*mat[3][1]-mat[2][1]*mat[3][0]));
    z=mat[0][3]*(mat[1][0]*(mat[2][1]*mat[3][2]-mat[2][2]*mat[3][1])-mat[1][1]*(mat[2][0]*mat[3][2]-mat[2][2]*mat[3][0])+mat[1][2]*(mat[2][0]*mat[3][1]-mat[2][1]*mat[3][0]));
    
	double val = w-x+y-z;
	if (fabs(val) < EPSILON) val = 0;
	
    return val;
}

bool IsOntheLine(int a, int m, int n)
{
	if (m == 0 || n ==0) return false;
	
	// they should be colinear
	Vertex target = GetVertex(a);
	Vertex edge1 = GetVertex(m);
	Vertex edge2 = GetVertex(n);
	
	if (Orient2D(a, m, n)!=0) return false;
	
	if (edge1.x != edge2.x)
		if ((target.x-edge2.x)/(edge1.x - edge2.x) > 0 && (target.x-edge2.x)/(edge1.x - edge2.x) < 1)
			return true;
	
	if (edge1.y != edge2.y)
		if ((target.y-edge2.y)/(edge1.y - edge2.y) > 0 && (target.y-edge2.y)/(edge1.y - edge2.y) < 1)
			return true;
	
	return false;
}

#endif
