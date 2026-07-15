#include <cmath>
#include <cstdio>
#include <cstdlib>

#include <GL/glut.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

// angle of rotation for the camera direction
float angle = 0.0f;
float realAngle = 0.0f;
// XYZ position of the camera
float eyex = -5.0f, eyey = 3.0f, eyez = 25.0f;
// XYZ position of the camera center
float x2 = 0.0f, y2 = 3.0f, z2 = 20.0f;

int cam = 1;

float carx = 0.0f;
float carz = 20.0f;

// Discrete speed level (0..5). Movement uses delta time so feel is FPS-independent.
int speed = 0;

// Units/sec at speed==1. Tuned so ~60 FPS matches the old per-frame speed*0.01 motion.
static const float kMoveScale = 0.6f;

static int lastTimeMs = 0;
static GLUquadric* quobj = nullptr;

bool willCollide(float x, float z)
{
	float boxX = carx + x;
	float boxZ = carz + z;

	boxX += cosf(realAngle) * 4.2f;
	boxZ += -sinf(realAngle) * 4.2f;

	if (((boxX > -28.0f && boxX < 28.0f) && (boxZ < 14.0f && boxZ > -14.0f)) ||
	    ((boxX > 69.0f || boxX < -69.0f) || (boxZ < -35.0f || boxZ > 35.0f)))
		return true;
	return false;
}

void drawCar()
{
	glTranslatef(0.0f, 1.0f, 0.0f);

	// Draw Wheels
	for (int i = 0; i < 2; i++) {
		for (int j = 0; j < 2; j++) {
			glColor3f(0.0f, 0.0f, 0.0f);
			glPushMatrix();
			glTranslatef(i * 3.0f, 0.0f, j * 3.0f);
			glutSolidTorus(0.2, 0.4, 30, 30);
			glColor3f(1.0f, 1.0f, 1.0f);
			gluDisk(quobj, 0.0, 0.2, 30, 30);
			glPopMatrix();
		}
		glPushMatrix();
		glTranslatef(i * 3.0f, 0.0f, 0.0f);
		gluCylinder(quobj, 0.2, 0.2, 3.0, 30, 30);
		glPopMatrix();
	}

	glTranslatef(0.0f, 0.4f, 0.4f);
	for (int i = 0; i < 2; i++) {
		for (int j = 0; j < 2; j++) {
			glColor3f(0.9f, 0.9f, 0.9f);
			glPushMatrix();
			glTranslatef(i * 3.0f, 0.0f, j * 2.2f);
			glutSolidTorus(0.3, 0.2, 30, 30);
			glPopMatrix();
		}
	}

	glPushMatrix();
	glColor3f(0.0f, 0.0f, 1.0f);
	glTranslatef(1.5f, 0.15f, 1.1f);
	glScalef(1.0f, 0.35f, 0.7f);
	glutSolidSphere(2.35, 30, 30);
	glPopMatrix();

	glPushMatrix();
	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
	glColor4ub(110, 200, 240, 100);
	glTranslatef(1.5f, 0.9f, 1.1f);
	glScalef(1.0f, 0.3f, 1.0f);
	glutSolidSphere(1.0, 30, 30);
	glDisable(GL_BLEND);
	glPopMatrix();

	glPushMatrix();
	glColor3f(1.0f, 1.0f, 1.0f);
	glTranslatef(3.6f, 0.1f, 1.1f);
	glScalef(0.3f, 0.15f, 1.0f);
	glRotatef(-30.0f, 0.0f, 0.0f, 1.0f);
	glutSolidCube(2.35);
	glPopMatrix();

	glPushMatrix();
	glColor3f(1.0f, 1.0f, 1.0f);
	glTranslatef(-0.7f, 0.4f, 1.1f);
	glScalef(0.3f, 0.15f, 1.0f);
	glRotatef(-30.0f, 0.0f, 0.0f, 1.0f);
	glutSolidCube(2.35);
	glPopMatrix();
}

void changeSize(int w, int h)
{
	if (h == 0)
		h = 1;
	float ratio = w * 1.0f / h;

	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
	glViewport(0, 0, w, h);
	gluPerspective(45.0f, ratio, 0.1f, 100.0f);
	glMatrixMode(GL_MODELVIEW);
}

void update(float dt)
{
	const float dx = cosf(realAngle) * speed * kMoveScale * dt;
	const float dz = -sinf(realAngle) * speed * kMoveScale * dt;

	if (willCollide(dx, dz)) {
		speed = 0;
		angle += 90.0f;
		if (angle >= 360.0f)
			angle -= 360.0f;
		realAngle = angle * static_cast<float>(M_PI) / 180.0f;
	} else {
		carx += dx;
		carz += dz;
	}

	if (cam == 1) {
		eyex = 7.0f * -cosf(realAngle) + carx;
		eyez = 7.0f * sinf(realAngle) + carz;
		x2 = carx;
		z2 = carz;
	}
}

void renderScene()
{
	const int now = glutGet(GLUT_ELAPSED_TIME);
	float dt = (now - lastTimeMs) / 1000.0f;
	lastTimeMs = now;
	// Clamp after stalls / first frame so we never jump the car.
	if (dt < 0.0f || dt > 0.05f)
		dt = 1.0f / 60.0f;

	update(dt);

	glClearColor(0.1f, 0.4f, 0.7f, 0.7f);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	glLoadIdentity();

	gluLookAt(eyex, eyey, eyez, x2, y2, z2, 0.0f, 1.0f, 0.0f);

	// Ground
	glColor3f(0.3f, 0.3f, 0.3f);
	glBegin(GL_QUADS);
	glVertex3f(-100.0f, 0.0f, -100.0f);
	glVertex3f(-100.0f, 0.0f, 100.0f);
	glVertex3f(100.0f, 0.0f, 100.0f);
	glVertex3f(100.0f, 0.0f, -100.0f);
	glEnd();

	// Outer wall
	glColor3f(1.0f, 0.0f, 0.0f);
	glPushMatrix();
	glScalef(2.0f, 10.0f, 1.0f);
	glRotatef(45.0f, 0.0f, 1.0f, 0.0f);
	glRotatef(90.0f, 1.0f, 0.0f, 0.0f);
	glutSolidTorus(1.0, 50.0, 30, 4);
	glPopMatrix();

	// Inner wall
	glColor3f(0.6f, 0.3f, 0.3f);
	glPushMatrix();
	glScalef(3.0f, 8.0f, 1.5f);
	glRotatef(45.0f, 0.0f, 1.0f, 0.0f);
	glRotatef(90.0f, 1.0f, 0.0f, 0.0f);
	glutSolidTorus(1.0, 12.0, 30, 4);
	glPopMatrix();

	glTranslatef(carx, 0.0f, carz);
	glRotatef(angle, 0.0f, 1.0f, 0.0f);
	drawCar();

	glutSwapBuffers();
}

void idle()
{
	glutPostRedisplay();
}

void processNormalKeys(unsigned char key, int /*x*/, int /*y*/)
{
	if (key == 'k') {
		if (cam == 1) {
			eyex = 0.0f;
			eyey = 99.0f;
			eyez = 0.8f;
			x2 = 0.0f;
			y2 = 0.0f;
			z2 = 0.0f;
			cam = 0;
		} else {
			eyex = carx - 7.0f;
			eyey = 3.0f;
			eyez = carz + 25.0f;
			x2 = carx;
			y2 = 3.0f;
			z2 = carz + 25.0f;
			cam = 1;
		}
	} else if (key == '+') {
		eyey -= 1.0f;
	} else if (key == '-') {
		eyey += 1.0f;
	} else if (key == 32) {
		speed = 0;
	} else if (key == 27) {
		exit(0);
	}
}

void processSpecialKeys(int key, int /*xx*/, int /*yy*/)
{
	switch (key) {
	case GLUT_KEY_LEFT:
		if (speed > 0) {
			angle += 1.0f;
			if (angle >= 360.0f)
				angle -= 360.0f;
			realAngle = angle * static_cast<float>(M_PI) / 180.0f;
		}
		break;
	case GLUT_KEY_RIGHT:
		if (speed > 0) {
			angle -= 1.0f;
			if (angle <= 0.0f)
				angle += 360.0f;
			realAngle = angle * static_cast<float>(M_PI) / 180.0f;
		}
		break;
	case GLUT_KEY_UP:
		if (speed < 5)
			speed += 1;
		break;
	case GLUT_KEY_DOWN:
		if (speed > 0)
			speed -= 1;
		break;
	}
}

int main(int argc, char** argv)
{
	glutInit(&argc, argv);
	glutInitDisplayMode(GLUT_DEPTH | GLUT_DOUBLE | GLUT_RGBA);
	glutInitWindowPosition(100, 100);
	glutInitWindowSize(1280, 720);
	glutCreateWindow("Car Game");

	// GL context exists now — safe to create GLU objects.
	quobj = gluNewQuadric();
	if (!quobj) {
		std::fprintf(stderr, "gluNewQuadric failed\n");
		return 1;
	}
	gluQuadricNormals(quobj, GLU_SMOOTH);

	lastTimeMs = glutGet(GLUT_ELAPSED_TIME);

	glutDisplayFunc(renderScene);
	glutReshapeFunc(changeSize);
	glutIdleFunc(idle);
	glutKeyboardFunc(processNormalKeys);
	glutSpecialFunc(processSpecialKeys);

	glEnable(GL_DEPTH_TEST);

	glutMainLoop();
	return 0;
}
