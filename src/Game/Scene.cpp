#include "Scene.h"
#include "CubeWithNormalsColored.h"

Scene::Scene(OpenGLWindow * window) :
	m_window(window)
{
	assert(window != nullptr);
}

Scene::~Scene()
{}

void Scene::drawRobotPart(const glm::mat4& parentMatrix, Transform& transform) {
	m_shader->setUniform("model", parentMatrix * transform.getMatrix(), false);
	glDrawArrays(GL_TRIANGLES, 0, 36);
}

void Scene::setRobotInitialScale()
{
	robotTransform.setScale(glm::vec3(0.75f, 0.75f, 0.75f));

	const auto torsoScale = glm::vec3(0.6f, 0.9f, 0.4f);
	torsoTransform.setScale(torsoScale);

	headTransform.setScale(glm::vec3(0.3f, 0.3f, 0.3f) / torsoScale);
	leftLegTransform.setScale(glm::vec3(0.1f, 0.6f, 0.1f) / torsoScale);
	rightLegTransform.setScale(glm::vec3(0.1f, 0.6f, 0.1f) / torsoScale);
	leftUpperArmTransform.setScale(glm::vec3(0.1f, 0.35f, 0.1f) / torsoScale);
	rightUpperArmTransform.setScale(glm::vec3(0.1f, 0.35f, 0.1f) / torsoScale);

	leftLowerArmTransform.setScale(glm::vec3(1.0f, 1.0f, 1.0f));
	rightLowerArmTransform.setScale(glm::vec3(1.0f, 1.0f, 1.0f));
}

void Scene::setRobotInitialPosition()
{
	torsoTransform.setPosition(glm::vec3(0.0f, 0.0f, 0.0f));
	headTransform.setPosition(glm::vec3(0.0f, 0.75f, 0.0f));
	leftLegTransform.setPosition(glm::vec3(-0.3f, -0.9f, 0.0f));
	rightLegTransform.setPosition(glm::vec3(0.3f, -0.9f, 0.0f));
	leftUpperArmTransform.setPosition(glm::vec3(-0.7f, 0.3f, 0.0f));
	rightUpperArmTransform.setPosition(glm::vec3(0.7f, 0.3f, 0.0f));
	leftLowerArmTransform.setPosition(glm::vec3(0.0f, -1.15f, 0.0f));
	rightLowerArmTransform.setPosition(glm::vec3(0.0f, -1.15f, 0.0f));

	robotTransform.setRotation(angleAxis(glm::radians(-45.0f), glm::vec3(0, 1, 0)));
}

void Scene::drawRobot() {
	// Robot
	glm::mat4 robotMatrix = robotTransform.getMatrix();
	// Torso
	glm::mat4 torsoMatrix = robotMatrix * torsoTransform.getMatrix();
	drawRobotPart(robotMatrix, torsoTransform);
	// Head
	drawRobotPart(torsoMatrix, headTransform);
	// Upper arms
	drawRobotPart(torsoMatrix, leftUpperArmTransform);
	drawRobotPart(torsoMatrix, rightUpperArmTransform);
	// Lower arms
	drawRobotPart(torsoMatrix * leftUpperArmTransform.getMatrix(), leftLowerArmTransform);
	drawRobotPart(torsoMatrix * rightUpperArmTransform.getMatrix(), rightLowerArmTransform);
	// Legs
	drawRobotPart(torsoMatrix, leftLegTransform);
	drawRobotPart(torsoMatrix, rightLegTransform);
}

void Scene::robotWalk() {
	const float angle = glm::radians(30.0f) * std::sin(animationTime * 4.0f);

	leftLegTransform = initialLeftLegTransform;
	leftLegTransform.rotateAroundPoint(glm::vec3(-0.3f, -0.45f, 0.0f), glm::vec3(angle, 0.0f, 0.0f));

	rightLegTransform = initialRightLegTransform;
	rightLegTransform.rotateAroundPoint(glm::vec3(0.3f, -0.45f, 0.0f), glm::vec3(-angle, 0.0f, 0.0f));

	leftUpperArmTransform = initialLeftUpperArmTransform;
	leftUpperArmTransform.rotateAroundPoint(glm::vec3(-0.3f, 0.3f, 0.0f), glm::vec3(-angle, 0.0f, 0.0f));

	rightUpperArmTransform = initialRightUpperArmTransform;
	rightUpperArmTransform.rotateAroundPoint(glm::vec3(0.3f, 0.3f, 0.0f),glm::vec3(angle, 0.0f, 0.0f));

	const float leftLowerArmAngle = glm::radians(-30.0f) * std::max(0.0f, std::sin(animationTime * 4.0f));
	const float rightLowerArmAngle = glm::radians(-30.0f) * std::max(0.0f, -std::sin(animationTime * 4.0f));

	leftLowerArmTransform = initialLeftLowerArmTransform;
	leftLowerArmTransform.rotateAroundPoint(glm::vec3(0.0f, -0.35f, 0.0f),glm::vec3(leftLowerArmAngle, 0.0f, 0.0f));

	rightLowerArmTransform = initialRightLowerArmTransform;
	rightLowerArmTransform.rotateAroundPoint(glm::vec3(0.0f, -0.35f, 0.0f),glm::vec3(rightLowerArmAngle, 0.0f, 0.0f));
}



void Scene::setupBuffers()
{
	// Setup VBO
	glGenBuffers(1, &vboID);
	glBindBuffer(GL_ARRAY_BUFFER, vboID);
	glBufferData(GL_ARRAY_BUFFER, sizeof(cubeVertWithNormalsColored), cubeVertWithNormalsColored, GL_STATIC_DRAW);

	// Setup VAO
	glGenVertexArrays(1, &vaoID);
	glBindVertexArray(vaoID);

	// Position
	glVertexAttribPointer(0, 3, GL_FLOAT, false, 9 * sizeof(float), nullptr);
	glEnableVertexAttribArray(0);

	// Normals
	glVertexAttribPointer(1, 3, GL_FLOAT, false, 9 * sizeof(float), (void*)(3 * sizeof(float)));
	glEnableVertexAttribArray(1);

	// Color
	glVertexAttribPointer(2, 3, GL_FLOAT, false, 9 * sizeof(float), (void*)(6 * sizeof(float)));
	glEnableVertexAttribArray(2);

	// Unbind
	glBindVertexArray(0);
	glBindBuffer(GL_ARRAY_BUFFER, 0);
}


bool Scene::init()
{
	try
	{
		//Load shader
		m_assets.addShaderProgram("shader", AssetManager::createShaderProgram("assets/shaders/vertex.glsl", "assets/shaders/fragment.glsl"));
		m_shader = m_assets.getShaderProgram("shader");
        m_shader->use();

		setupBuffers();

		// Enable backface culling
		glEnable(GL_CULL_FACE);
		glFrontFace(GL_CCW);
		glCullFace(GL_BACK);

		// Enable depth testing
		glEnable(GL_DEPTH_TEST);
		glDepthFunc(GL_LESS);
		glClearDepth(1.0);

		glClearColor(0.0f, 0.0f, 0.0f, 1.0f);

		lightTransform.setScale(glm::vec3(0.1f));

		// Initialize robot
		setRobotInitialPosition();
		setRobotInitialScale();
		initialLeftLegTransform = leftLegTransform;
		initialRightLegTransform = rightLegTransform;
		initialLeftUpperArmTransform = leftUpperArmTransform;
		initialRightUpperArmTransform = rightUpperArmTransform;
		initialLeftLowerArmTransform = leftLowerArmTransform;
		initialRightLowerArmTransform = rightLowerArmTransform;

        std::cout << "Scene initialization done\n";
        return true;
	}
	catch (std::exception& ex)
	{
	    throw std::logic_error("Scene initialization failed:\n" + std::string(ex.what()) + "\n");
	}
}

void Scene::render(float dt)
{
	glm::mat4 viewMatrix = lookAt(cameraPosition, glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 1.0f, 0.0f));
	glm::mat4 projectionMatrix = glm::perspective(glm::radians(30.0f), 1.0f / 1.0f, 0.1f, 100.0f);

	m_shader->use();
	m_shader->setUniform("view", viewMatrix, false);
	m_shader->setUniform("projection", projectionMatrix, false);
	m_shader->setUniform("time", animationTime);
	m_shader->setUniform("viewPosition", cameraPosition);

	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	// Activate VAO
	glBindVertexArray(vaoID);

	// Light
	glm::vec3 lightPosition(2.0f * std::cos(animationTime), 1.0f, 2.0f * std::sin(animationTime));
	lightTransform.setPosition(lightPosition);
	m_shader->setUniform("lightPosition", lightPosition);
	m_shader->setUniform("lightColor", glm::vec3(1.0f, 1.0f, 1.0f));

	drawRobot();

	// Draw light source
	m_shader->setUniform("model", lightTransform.getMatrix(), false);
	glDrawArrays(GL_TRIANGLES, 0, 36);

	// Unbind VAO
	glBindVertexArray(0);
}

void Scene::update(float dt)
{
	animationTime += dt;

	robotWalk();
}

OpenGLWindow * Scene::getWindow()
{
	return m_window;
}

void Scene::onKey(Key key, Action action, Modifier modifier)
{

}

void Scene::onMouseMove(MousePosition mouseposition)
{

}

void Scene::onMouseButton(MouseButton button, Action action, Modifier modifier)
{

}

void Scene::onMouseScroll(double xscroll, double yscroll)
{

}

void Scene::onFrameBufferResize(int width, int height)
{

}
void Scene::shutdown()
{

}
