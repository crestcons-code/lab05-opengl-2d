#include <windows.h>
#include <gl/glut.h>
#include "object.h"

using namespace std;

Object sprite01 = Object();
Object sprite02 = Object(500, 25);
Object sprite03 = Object(500, 25);
Object sprite04 = Object(400, 300);
Object sprite06 = Object(0, 100);

string text;
// Argument 1: Text, a string of characters to be rendered.
// Argument 2: Length of text.
// Argument 3 & 4: Top left corner (x, y) position to start draw.
// Argument 5: Font
void drawText(const char *text, GLint length, GLint x, GLint y, void *font){
	glMatrixMode(GL_PROJECTION);
	double *matrix = new double[16];
	glGetDoublev(GL_PROJECTION_MATRIX, matrix);
	glLoadIdentity();
	
	glOrtho(0, 800, 0, 600, -5, 5);
	
	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();
	
	glPushMatrix();
		glLoadIdentity();
		glRasterPos2i(x, y);
		for(int i=0; i<length; i++){
			glutBitmapCharacter(font, (int)text[i]);
		}
	glPopMatrix();
	
	glMatrixMode(GL_PROJECTION);
	glLoadMatrixd(matrix);
	glMatrixMode(GL_MODELVIEW);
}

void render(){
	glClearColor(1.0f, 1.0f, 1.0f, 1.0f); // white background
	
	// Canvas settings
	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
	gluOrtho2D(0, 800, 0, 600); // Set canvas to 800×600 pixels.
	
	glClear(GL_COLOR_BUFFER_BIT); // Load frame buffer.
	
	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();
	
	// Render code here
	glColor3f(1.0f, 0.0f, 0.0f); // Set red brush
	sprite01.drawPoint(400, 300, 10);
	
	glColor3f(0.0f, 1.0f, 0.0f); // Set green brush
	sprite01.drawLine(0, 0, 300, 300, 3.0);
	
	glColor3f(0.0f, 0.0f, 1.0f); // Set blue brush
	sprite01.drawTriangle(0, 0, 0, 100, 100, 100);
	
	glColor3f(0.0f, 1.0f, 1.0f); // Set cyan brush
	sprite01.drawQuad(200, 200, 400, 200, 400, 400, 200, 400);
	
	glColor3f(1.0f, 1.0f, 0.0f); // Set yellow brush.
	sprite01.drawRegularPolygon(450, 450, 50, 24, 0, 1, 1);
	
	sprite02.drawRect(500, 25, 100, 100);
	
	// Global translation
	sprite03.x = 500;
	sprite03.y = 25;
	sprite03.translate(150, 0);
	sprite03.drawRect(sprite03.x, sprite03.y, 100, 100);
	
	// Local rotation
	glColor3f(1.0f, 0.0f, 1.0f); // Set magenta brush.
	sprite04.rotate(-45, 400, 300);
	sprite04.drawTriangle(350, 250, 450, 250, 400, 350);
	glLoadIdentity(); // Reset the transformation.
	
	glColor3f(1.0f, 0.5f, 0.0f); // Set orange brush.
	sprite06.x = 0;
	sprite06.y = 100;
	sprite06.drawSineCurve(0, 799);
	
	// Text rendering
	glTranslated(50, 550, 0);
	glScalef(4, 4, 1);
	glTranslated(-50, -550, 0);	
	glColor3f(1.0f, 0.0f, 0.0f);
	text = "First text rendering.";
	drawText(text.data(), text.size(), 50, 550, GLUT_BITMAP_HELVETICA_18);
	glLoadIdentity();
	
	// Text shadowing
	// glColor3f(0.5f, 0.5f, 0.5f);
	// drawText(text.data(), text.size(), 51, 549, GLUT_BITMAP_HELVETICA_18);
	
	glFlush();
	glFinish();
}
int main(){
	glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
	glutInitWindowSize(800, 600);
	glutInitWindowPosition(0, 0);
	glutCreateWindow("2D objects");
	glutDisplayFunc(render); // Load render function.
	glutMainLoop(); // Loop frame forever.
	
	system("PAUSE");
	return 0;
}
