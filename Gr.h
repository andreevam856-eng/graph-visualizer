#ifndef GRAPH_H
#define GRAPH_H

#include <SFML/Graphics.hpp>
#include <vector>
#include <cmath>
#include <fstream>
#include <algorithm>
#include <unordered_map>
#include <sstream>
#include <iomanip>
using namespace sf;
using namespace std;

int selectedLoopDrag = -1;
int selectedLoopDragDrag = -1;
int selectedArc = -1;
int selectedArcDrag = -1;
int selectedNode = -1;
int selectedNodeDrag = -1;

Color fon(Color(201, 255, 228));
Color obvodka(Color(102, 204, 153));
Color tex(Color(51, 102, 102));
Color vud(Color(126, 237, 181));

int selectededge = -1;
// веса
int selectedWeightEdge = -1;
string weightInputString = "";
bool WeightEdge = false;
int selectedWeightArc = -1;
string weightInputStringArc = "";
bool WeightArc = false;
int selectedWeightLoop = -1;
string weightInputStringLoop = "";
bool WeightLoop = false;

struct GraphNode {
	int id; float x; float y; int label;
};

struct GraphEdge {
	int idFrom; int idTo; bool active; // есть ли ход
	float bezierOffset; float rombX, rombY; float t; float weight; bool showWeight;
};

struct Loop {
	int idLoop; bool activeLoop; float weightL; float rx; float ry; float radios; float anl;
};

struct GraphArc {
	int ArcFrom; int ArcTo; bool activeArc; float Offset; float rx; float ry; float weightA;
};

struct LabelIndex {
	int Label; int Index;
};

vector<GraphNode> graphNodes;
vector <GraphEdge> graphEdges;
vector <GraphArc> graphArcs;
vector<Loop> loops;

//сортировка label
vector<LabelIndex> labels;
void par() {
	labels.clear();
	LabelIndex l;
	for (int i = 0; i < graphNodes.size(); i++) {
		l.Label = graphNodes[i].label;
		l.Index = i;
		labels.push_back(l);
	}
	std::sort(labels.begin(), labels.end(), [](const LabelIndex& a, const LabelIndex& b) { return a.Label < b.Label; });
}

int findNodeIndex(int id) {
	// пробегает по graphNodes и возвращает индекс, где node.id == id
	for (int i = 0; i < graphNodes.size(); i++) {
		if (graphNodes[i].id == id) {
			return i;
		}
	}
	return -1;
}

vector<vector<int>> matrix;
void buildAdjacencyMatrix() {
	par();
	
	unordered_map<int, int> labelPos; // мар с упорядочением
	for (int i = 0; i < labels.size(); i++) {
		labelPos[labels[i].Label] = i; // label = позиция
	}

	int n = static_cast<int>(labels.size());
	matrix.clear();
	matrix.resize(n, vector<int>(n, 0));
	for (int i = 0; i < graphEdges.size(); i++) {
		int f = graphEdges[i].idFrom;  // айди начала
		int t = graphEdges[i].idTo;    // айди конца
		if (graphEdges[i].active) {
			int s = findNodeIndex(f); // индекс вершины фром
			int e = findNodeIndex(t); // индекс вершины то
			int InLabelS = graphNodes[s].label; // label  по индексу фром
			int InLabelE = graphNodes[e].label; // label по индексу То
			int Row = labelPos[InLabelS]; // ищем позицию индекс
			int Col = labelPos[InLabelE]; 
			matrix[Row][Col] += 1;
			matrix[Col][Row] += 1;
		}
	}
	for (int i = 0; i < loops.size(); i++) {
		int w = loops[i].idLoop;
		if (loops[i].activeLoop) {
			int n = findNodeIndex(w); // индекс вершины
			int N = labelPos[graphNodes[n].label];
			matrix[N][N] += 2;
		}
	}
	for (int k = 0; k < graphArcs.size(); k++) {
		int f = graphArcs[k].ArcFrom;
		int t = graphArcs[k].ArcTo;
		if (graphArcs[k].activeArc) {
			int fr = findNodeIndex(f);
			int to = findNodeIndex(t);
			int Row = labelPos[graphNodes[fr].label];
			int Col = labelPos[graphNodes[to].label];
			matrix[Row][Col] += 1;
		}
	}
}

int countNode = 0;
void addNode(float x, float y, int l) {
	GraphNode node;
	node.id = countNode;
	node.x = x;
	node.y = y;
	node.label = l;
	graphNodes.push_back(node);
	countNode++;
	buildAdjacencyMatrix();
}

void addEdge(int idF, int idT) {
	GraphEdge edge;
	int count = 0;
	for (int i = 0; i < graphEdges.size(); i++) {
		if (graphEdges[i].idFrom == idF && graphEdges[i].idTo == idT) count++;
	}
	edge.idFrom = idF; edge.idTo = idT;
	int IndexFrom = findNodeIndex(idF);
	int IndexTo = findNodeIndex(idT);
	edge.active = true;
	
	float x1 = graphNodes[IndexFrom].x;
	float y1 = graphNodes[IndexFrom].y;
	float x2 = graphNodes[IndexTo].x;
	float y2 = graphNodes[IndexTo].y;
	edge.rombX = (x2 + x1) / 2;
	edge.rombY = (y2 + y1) / 2;
	edge.t = 0.5f;
	edge.weight = 0.0f;

	graphEdges.push_back(edge);
	buildAdjacencyMatrix();
}

void addArc(int idFromA, int idToA) {
	GraphArc arc;
	arc.ArcFrom = idFromA; arc.ArcTo = idToA;
	int inFrom = findNodeIndex(idFromA);
	int inTo = findNodeIndex(idToA);
	arc.activeArc = true;
	arc.Offset = 0;
	float x1 = graphNodes[inFrom].x;
	float y1 = graphNodes[inFrom].y;
	float x2 = graphNodes[inTo].x;
	float y2 = graphNodes[inTo].y;
	arc.rx = (x1 + x2) / 2;
	arc.ry = (y1 + y2) / 2;
	arc.weightA = 0.0;
	graphArcs.push_back(arc);
	buildAdjacencyMatrix();
}

// ВЕРШИНЫ
int getNodeAtPosition(float x, float y) {
	for (int i = 0; i < graphNodes.size(); i++) {
		float pos_x = graphNodes[i].x;
		float pos_y = graphNodes[i].y;

		float dist = sqrt((x - pos_x)* (x - pos_x) + (y - pos_y)* (y - pos_y));
		if (dist < 20) {
			return i;
		}	
	}
	return -1;
}

float nodex, nodey;
float lastNodex, lastNodey;
void drawNodes(RenderWindow& window) {
	Font font;
	font.loadFromFile("C:/Windows/Fonts/Arial.ttf");
	// рисуем вершины
	for (int i = 0; i < graphNodes.size(); i++) {
		if (graphNodes[i].x <= 1350) {
			float radius = 10;
			CircleShape circle(radius);
			circle.setPosition(graphNodes[i].x - radius, graphNodes[i].y - radius);
			circle.setFillColor(Color(79, 140, 109));

			Text text;
			text.setFont(font);
			text.setString(to_string(graphNodes[i].label));
			text.setPosition(graphNodes[i].x - 34, graphNodes[i].y - 15);
			text.setCharacterSize(21);
			text.setFillColor(Color(79, 140, 109));

			window.draw(text);
			window.draw(circle);
		}
	}
}

void deleteNode(int idDellNode) {
	for (int i = 0; i < graphNodes.size(); i++) {
		if (graphNodes[i].id == idDellNode) {
			auto iter = graphNodes.cbegin();
			graphNodes.erase(iter + i);
			i--;
			buildAdjacencyMatrix();
			return;
		}
	}
}

// РЕБРА
int getEdgeAtPosition(float x, float y) {
	
		for (int i = 0; i < graphEdges.size(); i++) {
			float distr = sqrt((x - graphEdges[i].rombX)* (x - graphEdges[i].rombX) + (y - graphEdges[i].rombY)* (y - graphEdges[i].rombY));
			if (distr < 10.0) {
				return i;
			}
		}
	return -1;
}

bool loop = true;
void drawEdges(RenderWindow& window) {
	Font font;
	font.loadFromFile("C:/Windows/Fonts/Arial.ttf");
		for (int i = 0; i < graphEdges.size(); i++) {
			int f = graphEdges[i].idFrom; int t = graphEdges[i].idTo;
			int inF = findNodeIndex(f); int inT = findNodeIndex(t);
			if (graphEdges[i].active && graphEdges[i].idFrom != graphEdges[i].idTo) {
				float x1 = graphNodes[inF].x;
				float y1 = graphNodes[inF].y;
				float x2 = graphNodes[inT].x;
				float y2 = graphNodes[inT].y;
				
				float midx = (x1 + x2) / 2;
				float midy = (y1 + y2) / 2;
				float dx = x2 - x1;
				float dy = y2 - y1;
				
				float perpx = -dy;
				float perpy = dx;
				float offset = graphEdges[i].bezierOffset;
				float ctrlX, ctrlY, node_t;
				
				if (i == selectededge) {
					ctrlX = graphEdges[i].rombX ;
					ctrlY = graphEdges[i].rombY ;
					node_t = graphEdges[i].t;
				}
				else {
					ctrlX = graphEdges[i].rombX;
					ctrlY = graphEdges[i].rombY ;
					node_t = 0.5f;
				}
				VertexArray line(LinesStrip, 0);
				for (int t = 0; t <= 60; t++) {
					float dt = t / 60.0f;
					float x = (1 - dt) * (1 - dt) * x1 + 2 * (1 - dt) * dt * ctrlX + dt * dt * x2;
					float y = (1 - dt) * (1 - dt) * y1 + 2 * (1 - dt) * dt * ctrlY + dt * dt * y2;
					line.append(Vertex(Vector2f(x, y), Color::Black));
				}
				window.draw(line);

				RectangleShape romb(Vector2f(8.0f, 8.0f));
				romb.setPosition(ctrlX - 2, ctrlY - 4);
				romb.setRotation(45.0f);
				romb.setFillColor(Color(181, 211, 245));
				window.draw(romb);

				Text show;
				stringstream ss;
				ss << graphEdges[i].weight;
				show.setFont(font);
				show.setString(ss.str());
				show.setPosition(graphEdges[i].rombX + 5, graphEdges[i].rombY + 3);
				show.setCharacterSize(25);
				show.setFillColor(Color(68, 164, 219));
				window.draw(show);
			}
		}
}

void deleteEdge(float x, float y) {
	for (int i = 0; i < graphEdges.size(); i++) {
		if (abs(graphEdges[i].rombX - x) < 5 && abs(graphEdges[i].rombY - y) < 5) {
			auto iter = graphEdges.begin() + i;
			graphEdges.erase(iter);
			buildAdjacencyMatrix();
			return;
		}
	}
	
}

// ПЕТЛИ
void addLoop(int id, bool f) {
	selectedLoopDrag = -1;
	selectedWeightLoop = -1;
	WeightLoop = false;

	Loop looping;
	looping.idLoop = id;
	int i = findNodeIndex(id);
	
	looping.activeLoop = f;
	looping.weightL = 0.0;
	looping.radios = 30.0;
	looping.anl = 0.0;

	float cx = graphNodes[i].x;
	float cy = graphNodes[i].y - looping.radios;
	looping.rx = cx + looping.radios * cos(looping.anl);
	looping.ry = cy + looping.radios * sin(looping.anl);

	loops.push_back(looping);
	buildAdjacencyMatrix();
}

int getLoopAtPosition(float x, float y) {
	for (int i = 0; i < loops.size(); i++) {
		float dist = sqrt((x-loops[i].rx)* (x - loops[i].rx) + (y-loops[i].ry) * (y - loops[i].ry));
		if (dist < 10.0) {
			return i;
		}
	}
	return -1;
}

void drawLoop(RenderWindow& window) {
	Font font;
	font.loadFromFile("C:/Windows/Fonts/Arial.ttf");
	for (int i = 0; i < loops.size(); i++) {
		int loopId = loops[i].idLoop;
		int idL = findNodeIndex(loopId);
		if (loops[i].activeLoop) {
			float radius = loops[i].radios;
			float cx = graphNodes[idL].x;
			float cy = graphNodes[idL].y - radius;

			CircleShape circle(radius);
			circle.setPosition(cx-radius, cy - radius);
			circle.setFillColor(Color(255, 255, 255, 0));
			circle.setOutlineThickness(1.0f);
			circle.setOutlineColor(Color::Black);
			window.draw(circle);

			RectangleShape romb(Vector2f(8.0f, 8.0f));
			romb.setPosition(loops[i].rx -4, loops[i].ry -4);
			romb.setRotation(45.0f);
			romb.setFillColor(Color(41, 158, 194));
			window.draw(romb);

			Text show;
			stringstream ss;
			ss << loops[i].weightL;
			show.setFont(font);
			show.setString(ss.str());
			show.setPosition(loops[i].rx +5, loops[i].ry +3);
			show.setCharacterSize(25);
			show.setFillColor(Color(41, 158, 194));
			window.draw(show);
		}
	}
}

bool outLineLoop = true;
void deleteloop(float x, float y) { // получили индек
	for (int i = 0; i < loops.size(); i++) {
		if (abs(loops[i].rx - x) < 8 && abs(loops[i].ry - y) < 8) {
			//if (selectedLoopDrag == i) selectedLoopDrag = -1;
			//if (selectedLoopDragDrag == i) selectedLoopDragDrag = -1;
			//if (selectedWeightLoop == i) selectedWeightLoop = -1;
			
			auto iter = loops.begin() + i;
			loops.erase(iter);
			buildAdjacencyMatrix();
			return;
		}
	};
}

// ДУГИ
int getArcAtPosition(float x, float y) {
	for (int i = 0; i < graphArcs.size(); i++) {
		float distr = sqrt((x - graphArcs[i].rx)* (x - graphArcs[i].rx) + (y - graphArcs[i].ry)* (y - graphArcs[i].ry));
		if (distr < 10.0) {
			return i;
		}
	}
	return -1;
}

void drawArc(RenderWindow& window) {
	Font font;
	font.loadFromFile("C:/Windows/Fonts/Arial.ttf");
	for (int i = 0; i < graphArcs.size(); i++) {
		int fa = graphArcs[i].ArcFrom;
		int ta = graphArcs[i].ArcTo;
		int infa = findNodeIndex(fa);
		int inta = findNodeIndex(ta);
		if (graphArcs[i].activeArc) {
			float x1 = graphNodes[infa].x;
			float y1 = graphNodes[infa].y;
			float x2 = graphNodes[inta].x;
			float y2 = graphNodes[inta].y;
			float cx = graphArcs[i].rx;
			float cy = graphArcs[i].ry;

			VertexArray Left(Lines, 2);
			Left[0].color = Color::Black;
			Left[1].color = Color::Black;

			VertexArray Right(Lines, 2);
			Right[0].color = Color::Black;
			Right[1].color = Color::Black;

			VertexArray lina(LinesStrip, 0);
			float prevX = x1;
			float prevY = y1;
			float angle = 0;

			for (int t = 0; t <= 60; t++) {
				float dt = t / 60.0f;
				float x = (1 - dt) * (1 - dt) * x1 + 2 * (1 - dt) * dt * cx + dt * dt * x2;
				float y = (1 - dt) * (1 - dt) * y1 + 2 * (1 - dt) * dt * cy + dt * dt * y2;

				// Сохраняем направление для последних нескольких точек
				if (t > 0 && abs(dt - 0.85) < 0.01) {
					
					float dx = x - prevX;
					float dy = y - prevY;
					float len = sqrt(dx * dx + dy * dy);
					if (len > 0) {
						dx /= len;
						dy /= len;
					}
					angle = atan2f(dy, dx);

					float lenLine = 40;
					float alf = 0.5;

					float backX = x - cos(angle) * alf;
					float backY = y - sin(angle) * alf;

					float LeftX = backX - cos(angle - alf) * lenLine * 0.6f;
					float LeftY = backY - sin(angle - alf) * lenLine * 0.6f;
					float RightX = backX - cos(angle + alf) * lenLine * 0.6f;
					float RightY = backY - sin(angle + alf) * lenLine * 0.6f;
					Left[0].position = Vector2f(x, y);
					Left[1].position = Vector2f(LeftX, LeftY );
					Right[0].position = Vector2f(x, y);
					Right[1].position = Vector2f(RightX, RightY);
				}
				
				lina.append(Vertex(Vector2f(x, y), Color::Black));
				prevX = x;
				prevY = y;
			}

			// Ставим стрелку в конец дуги
					
			window.draw(lina);
			window.draw(Left);
			window.draw(Right);

			RectangleShape romb(Vector2f(8.0f, 8.0f));
			romb.setPosition(graphArcs[i].rx-4 , graphArcs[i].ry-4);
			romb.setRotation(45.0f);
			romb.setFillColor(Color(136, 235, 187));
			window.draw(romb);

			Text show;
			stringstream ss;
			ss << graphArcs[i].weightA;
			show.setFont(font);
			show.setString(ss.str());
			show.setPosition(graphArcs[i].rx + 5, graphArcs[i].ry + 3);
			show.setCharacterSize(25);
			show.setFillColor(Color(136, 235, 187));
			window.draw(show);
		}
	}
}

void deleteArc(float x, float y) {
	for (int i = 0; i < graphArcs.size(); i++) {
		if (abs(graphArcs[i].rx-x)<5 && abs(graphArcs[i].ry -y) < 5) { 
			auto iter = graphArcs.begin() + i;
			graphArcs.erase(iter);
			buildAdjacencyMatrix();
			return;
		}
	}
}

int findLabel(int id) {
	int n = 1;
	bool f = false;
	do {
		f = true;
		for (int i = 0; i < graphNodes.size(); i++) {
			if (graphNodes[i].label == n) {
				n++;
				f = false;
				break;
			}
		}
	} while (!f);
	return n;
}

// ------------------------------------делаем меню------------------------------------------------
void printMenu(RenderWindow& window) {
	Font font;
	font.loadFromFile("C:/Windows/Fonts/Arial.ttf");
	float height = 50, weight = 200;
	RectangleShape addN(Vector2f(weight, height));

	Color fon(Color(201, 255, 228));
	Color obvodka(Color(102, 204, 153));
	Color tex(Color(51, 102, 102));

	addN.setPosition(1400, 50); addN.setFillColor(fon);
	addN.setOutlineThickness(10.0f); addN.setOutlineColor(obvodka);
	Text tL1, tL2;
	tL1.setFont(font); tL1.setString(L"Добавить"); tL1.setPosition(1450, 48); tL1.setCharacterSize(25);
	tL1.setFillColor(tex); //tL1.setOutlineThickness(0.5f); tL1.setOutlineColor(Color(144, 208, 245));
	tL2.setFont(font); tL2.setString(L"вершину"); tL2.setPosition(1450, 70); tL2.setCharacterSize(25);
	tL2.setFillColor(tex); //tL2.setOutlineThickness(0.5f); tL2.setOutlineColor(Color(144, 208, 245));

	RectangleShape delN(Vector2f(weight, height));
	delN.setPosition(1650, 50); delN.setFillColor(fon);
	delN.setOutlineThickness(10.0f); delN.setOutlineColor(obvodka);
	Text tN1, tN2;
	tN1.setFont(font); tN1.setString(L"Удалить"); tN1.setPosition(1700, 48); tN1.setCharacterSize(25); tN1.setFillColor(tex);
	//tN1.setOutlineThickness(1.0f); tN1.setOutlineColor(Color(158, 192, 229));
	tN2.setFont(font); tN2.setString(L"вершину"); tN2.setPosition(1700, 70); tN2.setCharacterSize(25); tN2.setFillColor(tex);
	//tN2.setOutlineThickness(1.0f); tN2.setOutlineColor(Color(158, 192, 229));

	RectangleShape addE(Vector2f(weight, height));
	addE.setPosition(1400, 140); addE.setFillColor(fon);
	addE.setOutlineThickness(10.0f); addE.setOutlineColor(obvodka);
	Text tE1, tE2;
	tE1.setFont(font); tE1.setString(L"Добавить"); tE1.setPosition(1450, 139); tE1.setCharacterSize(25);
	tE1.setFillColor(tex); //tE1.setOutlineThickness(1.0f); tE1.setOutlineColor(Color(158, 192, 229));
	tE2.setFont(font); tE2.setString(L"ребро"); tE2.setPosition(1460, 160); tE2.setCharacterSize(25);
	tE2.setFillColor(tex); //tE2.setOutlineThickness(1.0f); tE2.setOutlineColor(Color(158, 192, 229));

	RectangleShape delE(Vector2f(weight, height));
	delE.setPosition(1650, 140); delE.setFillColor(fon);
	delE.setOutlineThickness(10.0f); delE.setOutlineColor(obvodka);
	Text DE, DE2;
	DE.setFont(font); DE.setString(L"Удалить"); DE.setPosition(1700, 139); DE.setCharacterSize(25);
	DE.setFillColor(tex); //DE.setOutlineThickness(1.0f); DE.setOutlineColor(Color(158, 192, 229));
	DE2.setFont(font); DE2.setString(L"ребро"); DE2.setPosition(1710, 160); DE2.setCharacterSize(25);
	DE2.setFillColor(tex); //DE2.setOutlineThickness(1.0f); DE2.setOutlineColor(Color(158, 192, 229));

	RectangleShape addL(Vector2f(weight, height));
	addL.setPosition(1400, 230); addL.setFillColor(fon);
	addL.setOutlineThickness(10.0f); addL.setOutlineColor(obvodka);
	Text AL, AL2;
	AL.setFont(font); AL.setString(L"Добавить"); AL.setPosition(1450, 229); AL.setCharacterSize(25);
	AL.setFillColor(tex); //AL.setOutlineThickness(1.0f); AL.setOutlineColor(Color(158, 192, 229));
	AL2.setFont(font); AL2.setString(L"петлю"); AL2.setPosition(1466, 250); AL2.setCharacterSize(25);
	AL2.setFillColor(tex); //AL2.setOutlineThickness(1.0f); AL2.setOutlineColor(Color(158, 192, 229));

	RectangleShape delL(Vector2f(weight, height));
	delL.setPosition(1650, 230); delL.setFillColor(fon);
	delL.setOutlineThickness(10.0f); delL.setOutlineColor(obvodka);
	Text DL, DL2;
	DL.setFont(font); DL.setString(L"Удалить"); DL.setPosition(1700, 229); DL.setCharacterSize(25);
	DL.setFillColor(tex); //DL.setOutlineThickness(1.0f); DL.setOutlineColor(Color(158, 192, 229));
	DL2.setFont(font); DL2.setString(L"петлю"); DL2.setPosition(1710, 250); DL2.setCharacterSize(25);
	DL2.setFillColor(tex); //DL2.setOutlineThickness(1.0f); DL2.setOutlineColor(Color(158, 192, 229));

	RectangleShape addA(Vector2f(weight, height));
	addA.setPosition(1400, 320); addA.setFillColor(fon);
	addA.setOutlineThickness(10.0f); addA.setOutlineColor(obvodka);
	Text DA1, DA2;
	DA1.setFont(font); DA1.setString(L"Добавить"); DA1.setPosition(1450, 319); DA1.setCharacterSize(25);
	DA1.setFillColor(tex); //DA1.setOutlineThickness(1.0f); DA1.setOutlineColor(Color(158, 192, 229));
	DA2.setFont(font); DA2.setString(L"дугу"); DA2.setPosition(1475, 340); DA2.setCharacterSize(25);
	DA2.setFillColor(tex); //DA2.setOutlineThickness(1.0f); DA2.setOutlineColor(Color(158, 192, 229));

	RectangleShape delA(Vector2f(weight, height));
	delA.setPosition(1650, 320); delA.setFillColor(fon);
	delA.setOutlineThickness(10.0f); delA.setOutlineColor(obvodka);
	Text da1, da2;
	da1.setFont(font); da1.setString(L"Удалить"); da1.setPosition(1700, 319); da1.setCharacterSize(25);
	da1.setFillColor(tex); //da1.setOutlineThickness(1.0f); da1.setOutlineColor(Color(158, 192, 229));
	da2.setFont(font); da2.setString(L"дугу"); da2.setPosition(1720, 340); da2.setCharacterSize(25);
	da2.setFillColor(tex); //da2.setOutlineThickness(1.0f); da2.setOutlineColor(Color(158, 192, 229));

	RectangleShape AMat(Vector2f(weight * 2, height / 2 + 10));
	AMat.setPosition(1420, 410); AMat.setFillColor(fon);
	AMat.setOutlineThickness(10.0f); AMat.setOutlineColor(obvodka);
	Text A;
	A.setFont(font); A.setString(L"Матрица смежности"); A.setPosition(1500, 410); A.setCharacterSize(25);
	A.setFillColor(tex); //A.setOutlineThickness(1.0f); A.setOutlineColor(Color(158, 192, 229));

	RectangleShape InMat(Vector2f(weight * 2, height / 2 + 10));
	InMat.setPosition(1420, 480); InMat.setFillColor(fon);
	InMat.setOutlineThickness(10.0f); InMat.setOutlineColor(obvodka);
	Text Ai;
	Ai.setFont(font); Ai.setString(L"Матрица инцидентности"); Ai.setPosition(1485, 480); Ai.setCharacterSize(25);
	Ai.setFillColor(tex); //Ai.setOutlineThickness(1.0f); Ai.setOutlineColor(Color(158, 192, 229));

	RectangleShape WMat(Vector2f(weight * 2, height / 2 + 10));
	WMat.setPosition(1420, 550); WMat.setFillColor(fon);
	WMat.setOutlineThickness(10.0f); WMat.setOutlineColor(obvodka);
	Text Aw;
	Aw.setFont(font); Aw.setString(L"     Матрица весов"); Aw.setPosition(1485, 550); Aw.setCharacterSize(25);
	Aw.setFillColor(tex); //Ai.setOutlineThickness(1.0f); Ai.setOutlineColor(Color(158, 192, 229));

	RectangleShape AllDel(Vector2f(weight * 2, height / 2 + 10));
	AllDel.setPosition(1420, 690); AllDel.setFillColor(fon);
	AllDel.setOutlineThickness(10.0f); AllDel.setOutlineColor(obvodka);
	Text AD;
	AD.setFont(font); AD.setString(L"     Удалить граф"); AD.setPosition(1485, 690); AD.setCharacterSize(25);
	AD.setFillColor(tex); //Ai.setOutlineThickness(1.0f); Ai.setOutlineColor(Color(158, 192, 229));

	RectangleShape DegNode(Vector2f(weight * 2, height / 2 + 10));
	DegNode.setPosition(1420, 620); DegNode.setFillColor(fon);
	DegNode.setOutlineThickness(10.0f); DegNode.setOutlineColor(obvodka);
	Text DN;
	DN.setFont(font); DN.setString(L"   Показать степени"); DN.setPosition(1485, 620); DN.setCharacterSize(25);
	DN.setFillColor(tex); //Ai.setOutlineThickness(1.0f); Ai.setOutlineColor(Color(158, 192, 229));

	window.draw(addN); window.draw(tL1); window.draw(tL2);
	window.draw(delN); window.draw(tN1); window.draw(tN2);
	window.draw(addE); window.draw(tE1); window.draw(tE2);
	window.draw(delE); window.draw(DE); window.draw(DE2);
	window.draw(addL); window.draw(AL); window.draw(AL2);
	window.draw(delL); window.draw(DL); window.draw(DL2);
	window.draw(addA); window.draw(DA1); window.draw(DA2);
	window.draw(delA); window.draw(da1); window.draw(da2);
	window.draw(AMat); window.draw(A); window.draw(InMat); window.draw(Ai); window.draw(WMat); window.draw(Aw);
	window.draw(AllDel); window.draw(AD);
	window.draw(DegNode); window.draw(DN);
}

// ------------------------------------Матрица смежности------------------------------------------------
void adjacency_matrix() {
	ofstream AMatrix("AMatrix.txt");
	int n = static_cast<int>(graphNodes.size());
	if (AMatrix) {
		for (int i = 0; i < n; i++) {
			for (int j = 0; j < n; j++) {
				AMatrix << setw(6) << " " << matrix[i][j] << " ";
			}
			AMatrix << endl;
		}
	}
	AMatrix.close();
}

float hm = 300; float wm = 300;
RectangleShape Rec(Vector2f(300, 300));
RectangleShape Soxranit(Vector2f(290, 30));
RectangleShape Zakrit(Vector2f(30, 30));
RectangleShape Zakrit1(Vector2f(5, 25));
RectangleShape Zakrit2(Vector2f(5, 25));
float matX = 1200; float matY = 410;
float lastX, lastY;
bool draggingMatrix = false, NewColorSoxranitA = false;
void PrintAjMatrix(RenderWindow& window) {
	
	int StX = 1200; int StY = 410; 
	float x = 25.0f;
	int n = static_cast<int>(graphNodes.size());

	float cell = 35.0f;
	float nw = n * cell + 50;
	float nh = n * cell + 50;

	float w = max(nw, 300.0f);
	float h = max(nh, 300.0f);
	hm = h; wm = w;
	RectangleShape Rec(Vector2f(h, w));
	Rec.setFillColor(fon);
	
	Rec.setPosition(matX, matY);
	Rec.setOutlineThickness(10);
	Rec.setOutlineColor(obvodka);
	window.draw(Rec);

	RectangleShape Soxranit(Vector2f(wm - 10, 30));
	if (NewColorSoxranitA) Soxranit.setFillColor(vud);
	else Soxranit.setFillColor(fon);
	Soxranit.setPosition(matX-10, matY-40);
	window.draw(Soxranit);

	Zakrit.setFillColor(obvodka);
	Zakrit.setPosition(matX + w-20, matY - 40);
	window.draw(Zakrit);

	Zakrit1.setFillColor(Color(68, 73, 219));
	Zakrit1.setPosition(matX + w-2, matY - 36);
	Zakrit1.setRotation(45);
	window.draw(Zakrit1);

	Zakrit2.setFillColor(Color(68, 73, 219));
	Zakrit2.setPosition(matX + w+5, matY - 19);
	Zakrit2.setRotation(129);
	window.draw(Zakrit2);

	Font font;
	font.loadFromFile("C:/Windows/Fonts/Arial.ttf");
	Text T1, T2, tg, tv;

	for (int g = 0; g < graphNodes.size(); g++) {
		tg.setFont(font);
		tg.setString(to_string(labels[g].Label));
		tg.setPosition(cell+5+matX + g * cell, matY );
		tg.setCharacterSize(25);
		//textv.setCharacterSize(min(21.0f, 300.0f / graphNodes.size()));
		tg.setFillColor(Color(143, 199, 171));
		window.draw(tg);
	}

	for (int v = 0; v < graphNodes.size(); v++) {
		tv.setFont(font);
		tv .setString(to_string(labels[v].Label));
		tv.setPosition(matX + 10 , matY + v * cell + cell+10);
		tv.setCharacterSize(25);
		tv.setFillColor(Color(143, 199, 171));
		window.draw(tv);
	}

	for (int i = 0; i < graphNodes.size(); i++) {
		for (int j = 0; j < graphNodes.size(); j++) {
			string t = to_string(matrix[i][j]);
			T1.setFont(font);
			T1.setString(t); 
			T1.setPosition(matX + (j+1)*cell+10, matY + (i+1)*cell+10);
			T1.setCharacterSize(25);
			T1.setFillColor(Color::Black); 
			window.draw(T1);
		}
	}

	T2.setFont(font);
	T2.setString(L"Сохранить");
    T2.setPosition(matX +10 , matY - 40);
	T2.setCharacterSize(25);
	T2.setFillColor(Color(68, 164, 219));
	window.draw(T2);
}

bool getMatrixA(float mx, float my) {
	if (mx >= matX && mx <= matX+hm && my >= matY && my <= matY+wm) return true;
	else return false;
}

// -----------------------------------------Матрица инцидентности------------------------------------------------
vector<vector<int>> MatrixIn;
void buildMatrixIn() {
	par();

	int r = static_cast<int>(graphNodes.size());
	int c = static_cast<int>(graphEdges.size());
	int a = static_cast<int>(graphArcs.size());
	int l = static_cast<int>(loops.size());
	MatrixIn.clear();
	MatrixIn.resize(r, vector<int>(c+a+l, 0));
	
	unordered_map<int, int> labelPos; // мар с упорядочением
	for (int i = 0; i < labels.size(); i++) {
		labelPos[labels[i].Label] = i; // label = позиция
	}

	for (int i = 0; i < graphEdges.size(); i++) {
		int idFrom = graphEdges[i].idFrom;
		int idTo = graphEdges[i].idTo;
		if (graphEdges[i].active) {
			int f = findNodeIndex(idFrom);
			int t = findNodeIndex(idTo);
			int IndexIdFrom = graphNodes[f].label;
			int IndexIdTo = graphNodes[t].label;
			int Row1 = labelPos[IndexIdFrom];
			int Row2 = labelPos[IndexIdTo];
			MatrixIn[Row1][i] = 1;
			MatrixIn[Row2][i] = 1;
		}
	}

	for (int i = 0; i < graphArcs.size(); i++) {
		int idFrom = graphArcs[i].ArcFrom;
		int idTo = graphArcs[i].ArcTo;
		int f = findNodeIndex(idFrom);
		int t = findNodeIndex(idTo);
		int IndexidFrom = labelPos[graphNodes[f].label];
		int IndexidTo = labelPos[graphNodes[t].label];
		MatrixIn[IndexidFrom][c+i] = 1;
		MatrixIn[IndexidTo][c+i] = -1;
	}

	for (int i = 0; i < loops.size(); i++) {
		int id = loops[i].idLoop;
		int in = findNodeIndex(id);
		int row = labelPos[graphNodes[in].label];
		MatrixIn[row][c+a+i] = 2;
	}
}

bool draggingMatrixI = false;
float matXin = 1200; float matYin = 410;
float lastXin, lastYin;
float hmi = 300; float wmi = 300;

bool NewColorSoxranit = false;
RectangleShape RecIn(Vector2f(300, 300));
RectangleShape SoxranitIn(Vector2f(290, 30));
RectangleShape ZakritIn(Vector2f(30, 30));
RectangleShape Zakrit1In(Vector2f(5, 25));
RectangleShape Zakrit2In(Vector2f(5, 25));
void PrintInMatrix(RenderWindow& window) {
	buildMatrixIn();
	RecIn.setFillColor(Color::White);

	int n = static_cast<int>(graphNodes.size());
	int a = static_cast<int>(graphArcs.size());
	int e = static_cast<int>(graphEdges.size());
	int l = static_cast<int>(loops.size());

	float StX = 1200; float StY = 410;
	float x = 25.0f;

	float cell = 35.0f;
	float nwi = (a+l+e) * cell + 60;
	float nhi = n * cell + 70;

	float wi = max(nwi, 300.0f);
	float hi = max(nhi, 300.0f);
	hmi = hi; wmi = wi;

	RectangleShape RecIn(Vector2f(wi, hi));
	RecIn.setFillColor(fon);
	RecIn.setPosition(matXin, matYin);
	RecIn.setOutlineThickness(10);
	RecIn.setOutlineColor(obvodka);
	window.draw(RecIn);

	RectangleShape SoxranitIn(Vector2f(wmi - 10, 30));
	if (NewColorSoxranit) SoxranitIn.setFillColor(vud);
	else SoxranitIn.setFillColor(fon);
	SoxranitIn.setPosition(matXin - 10, matYin - 40);
	window.draw(SoxranitIn);

	ZakritIn.setFillColor(obvodka);
	ZakritIn.setPosition(matXin + wi-20, matYin - 40);
	window.draw(ZakritIn);

	Zakrit1In.setFillColor(Color(68, 73, 219));
	Zakrit1In.setPosition(matXin + wmi-2, matYin - 36);
	Zakrit1In.setRotation(45);
	window.draw(Zakrit1In);

	Zakrit2In.setFillColor(Color(68, 73, 219));
	Zakrit2In.setPosition(matXin + wmi + 5, matYin - 19);
	Zakrit2In.setRotation(129);
	window.draw(Zakrit2In);

	Font font;
	font.loadFromFile("C:/Windows/Fonts/Arial.ttf");
	Text T, T2, T3, T4, T5, T6;

	for (int v = 0; v < n; v++) {
		string t = to_string(labels[v].Label);
		T3.setFont(font);
		T3.setString(t);
		T3.setPosition(matXin + 10, matYin + v * cell + 60);
		T3.setCharacterSize(25);
		T3.setFillColor(Color(143, 199, 171));
		window.draw(T3);
	}

	for (int g = 0; g < graphEdges.size(); g++) {
		if (graphEdges[g].active) {
			int idFrom = graphEdges[g].idFrom; // айди фром
			int idTo = graphEdges[g].idTo;     // айди то
			
			int f = findNodeIndex(idFrom); // их индексы
			int t = findNodeIndex(idTo);
			int IndexIdFrom = graphNodes[f].label; // их номера
			int IndexIdTo = graphNodes[t].label;
			
			string w = to_string(IndexIdFrom);
			T4.setFont(font);
			T4.setString(w);
			T4.setPosition(matXin + g*cell + cell + 10, matYin -5);
			T4.setCharacterSize(25);
			T4.setFillColor(Color(143, 199, 171));

			
			T5.setFont(font);
			T5.setString("|");
			T5.setPosition(matXin + g * cell + cell + 13, matYin + 15);
			T5.setCharacterSize(25);
			T5.setFillColor(Color(143, 199, 171));

			string h = to_string(IndexIdTo);
			T6.setFont(font);
			T6.setString(h);
			T6.setPosition(matXin + g * cell + cell + 10, matYin + 40);
			T6.setCharacterSize(25);
			T6.setFillColor(Color(143, 199, 171));

			window.draw(T4); window.draw(T5); window.draw(T6);
		}
	}

	Text t1, t2, t3, t4;
	for (int g = 0; g < graphArcs.size() ; g++) {
		if (graphArcs[g].activeArc) {
			int c = g + e;
			int idFrom = graphArcs[g].ArcFrom; // айди фром
			int idTo = graphArcs[g].ArcTo;     // айди то

			int f = findNodeIndex(idFrom); // их индексы
			int t = findNodeIndex(idTo);
			int IndexIdFrom = graphNodes[f].label; // их номера
			int IndexIdTo = graphNodes[t].label;

			string w = to_string(IndexIdFrom);
			t1.setFont(font);
			t1.setString(w);
			t1.setPosition(matXin + c * cell + cell + 10, matYin - 5);
			t1.setCharacterSize(25);
			t1.setFillColor(Color(143, 199, 171));

			t2.setFont(font);
			t2.setString('|');
			t2.setPosition(matXin + c * cell + cell + 13, matYin + 15);
			t2.setCharacterSize(25);
			t2.setFillColor(Color(143, 199, 171));

			t3.setFont(font);
			t3.setString('v');
			t3.setPosition(matXin + c * cell + cell + 10, matYin + 21);
			t3.setCharacterSize(25);
			t3.setFillColor(Color(143, 199, 171));

			string h = to_string(IndexIdTo);
			t4.setFont(font);
			t4.setString(h);
			t4.setPosition(matXin + c * cell + cell + 10, matYin + 40);
			t4.setCharacterSize(25);
			t4.setFillColor(Color(143, 199, 171));

			window.draw(t1); window.draw(t2); window.draw(t3); window.draw(t4); 
		}
	}
	Text l1, l2,l3;
	for (int g = 0; g < l; g++) {
		if (loops[g].activeLoop) {
			int idFrom = loops[g].idLoop; // айди фром
			int f = findNodeIndex(idFrom); // их индекс
			int IndexIdFrom = graphNodes[f].label; // их номера

			int c = g + e + a;
			string w = to_string(IndexIdFrom);
			l1.setFont(font);
			l1.setString(w);
			l1.setPosition(matXin + c * cell + cell + 10, matYin - 5);
			l1.setCharacterSize(25);
			l1.setFillColor(Color(143, 199, 171));


			l2.setFont(font);
			l2.setString("|");
			l2.setPosition(matXin + c * cell + cell + 13, matYin + 15);
			l2.setCharacterSize(25);
			l2.setFillColor(Color(143, 199, 171));

			string h = to_string(IndexIdFrom);
			l3.setFont(font);
			l3.setString(h);
			l3.setPosition(matXin + c * cell + cell + 10, matYin + 40);
			l3.setCharacterSize(25);
			l3.setFillColor(Color(143, 199, 171));

			window.draw(l1); window.draw(l2); window.draw(l3);
		}
	}


	for (int i = 0; i < labels.size(); i++) {
		for (int j = 0; j < graphEdges.size()+a+l; j++) {
			string t = to_string(MatrixIn[i][j]);
			T.setFont(font);
			T.setString(t);
			T.setPosition(matXin + j * cell + 10 + cell, matYin + i * cell + 30 + cell);
			T.setCharacterSize(25);
			T.setFillColor(Color::Black);
			window.draw(T);
		}
	}

	T2.setFont(font);
	T2.setString(L"Сохранить");
	T2.setPosition(matXin + 10, matYin - 40);
	T2.setCharacterSize(25);
	T2.setFillColor(Color(68, 164, 219));
	window.draw(T2);
}

bool getMatrixI(float mx, float my) {
	if (mx >= matXin && mx <= matXin + hmi && my >= matYin && my <= matYin + wmi) return true;
	else return false;
}

void incidence_matrix() {
	buildMatrixIn();
	ofstream file;
	file.open("IMatrix.txt");
	int r = static_cast<int>(graphNodes.size());
	int c = static_cast<int>(graphEdges.size());
	int a = static_cast<int>(graphArcs.size());
	int l = static_cast<int>(loops.size());
	if (file) {
		for (int i = 0; i < r; i++) {
			for (int j = 0; j < c + a + l; j++) {
				file << setw(6) << " " << MatrixIn[i][j] << " ";
			}
			file << endl;
		}
	}
	file.close();
}

//------------------------------------------------------Мартрица весов------------------------------------------------------
bool MIN = false, MAX = false, SUM = false;
bool showWeight = false;
vector<vector<float>> MatrixWeight;
void buildMatrixWeight() {
	par();
	int n = static_cast<int>(labels.size());
	MatrixWeight.clear();
	MatrixWeight.resize(n, vector<float>(n, 0));
}

void buildMinMatrixWeight() {
	par();
	int n = static_cast<int>(labels.size());
	MatrixWeight.clear();
	MatrixWeight.resize(n, vector<float>(n, 10000));

	unordered_map<int, int> labelPos; // мар с упорядочением
	for (int i = 0; i < labels.size(); i++) {
		labelPos[labels[i].Label] = i; // label = позиция
	}

	for (int i = 0; i < graphEdges.size(); i++) {
		int f = graphEdges[i].idFrom;  // айди начала
		int t = graphEdges[i].idTo;    // айди конца
		if (graphEdges[i].active) {
			int s = findNodeIndex(f); // индекс вершины фром
			int e = findNodeIndex(t); // индекс вершины то
			int InLabelS = graphNodes[s].label; // label  по индексу фром
			int InLabelE = graphNodes[e].label; // label по индексу То
			int Row = labelPos[InLabelS]; // ищем позицию индекс
			int Col = labelPos[InLabelE];
			if (MatrixWeight[Row][Col] > graphEdges[i].weight) {
				MatrixWeight[Row][Col] = graphEdges[i].weight;
				MatrixWeight[Col][Row] = graphEdges[i].weight;
			}
		}
	}

	for (int k = 0; k < graphArcs.size(); k++) {
		int f = graphArcs[k].ArcFrom;
		int t = graphArcs[k].ArcTo;
		if (graphArcs[k].activeArc) {
			int fr = findNodeIndex(f);
			int to = findNodeIndex(t);
			int Row = labelPos[graphNodes[fr].label];
			int Col = labelPos[graphNodes[to].label];
			if (MatrixWeight[Col][Row] > graphArcs[k].weightA) MatrixWeight[Col][Row] = graphArcs[k].weightA;
		}
	}

	for (int k = 0; k < loops.size(); k++) {
		int f = loops[k].idLoop;
		if (loops[k].activeLoop) {
			int fr = findNodeIndex(f);
			int Row = labelPos[graphNodes[fr].label];
			if (MatrixWeight[Row][Row] > loops[k].weightL) MatrixWeight[Row][Row] = loops[k].weightL;
		}
	}	
}

void buildMaxMatrixWeight() {
	par();
	int n = static_cast<int>(labels.size());
	MatrixWeight.clear();
	MatrixWeight.resize(n, vector<float>(n, 0));

	unordered_map<int, int> labelPos; // мар с упорядочением
	for (int i = 0; i < labels.size(); i++) {
		labelPos[labels[i].Label] = i; // label = позиция
	}

	for (int i = 0; i < graphEdges.size(); i++) {
		int f = graphEdges[i].idFrom;  // айди начала
		int t = graphEdges[i].idTo;    // айди конца
		if (graphEdges[i].active) {
			int s = findNodeIndex(f); // индекс вершины фром
			int e = findNodeIndex(t); // индекс вершины то
			int InLabelS = graphNodes[s].label; // label  по индексу фром
			int InLabelE = graphNodes[e].label; // label по индексу То
			int Row = labelPos[InLabelS]; // ищем позицию индекс
			int Col = labelPos[InLabelE];
			if (MatrixWeight[Row][Col] < graphEdges[i].weight) {
				MatrixWeight[Row][Col] = graphEdges[i].weight;
				MatrixWeight[Col][Row] = graphEdges[i].weight;
			}
		}
	}

	for (int k = 0; k < graphArcs.size(); k++) {
		int f = graphArcs[k].ArcFrom;
		int t = graphArcs[k].ArcTo;
		if (graphArcs[k].activeArc) {
			int fr = findNodeIndex(f);
			int to = findNodeIndex(t);
			int Row = labelPos[graphNodes[fr].label];
			int Col = labelPos[graphNodes[to].label];
			if (MatrixWeight[Col][Row] < graphArcs[k].weightA) MatrixWeight[Col][Row] = graphArcs[k].weightA;
		}
	}

	for (int k = 0; k < loops.size(); k++) {
		int f = loops[k].idLoop;
		if (loops[k].activeLoop) {
			int fr = findNodeIndex(f);
			int Row = labelPos[graphNodes[fr].label];
			if (MatrixWeight[Row][Row] < loops[k].weightL) MatrixWeight[Row][Row] = loops[k].weightL;
		}
	}

}

void buildSumMatrixWeight() {
	par();
	int n = static_cast<int>(labels.size());
	MatrixWeight.clear();
	MatrixWeight.resize(n, vector<float>(n, 0));

	unordered_map<int, int> labelPos; // мар с упорядочением
	for (int i = 0; i < labels.size(); i++) {
		labelPos[labels[i].Label] = i; // label = позиция
	}

	for (int i = 0; i < graphEdges.size(); i++) {
		int f = graphEdges[i].idFrom;  // айди начала
		int t = graphEdges[i].idTo;    // айди конца
		if (graphEdges[i].active) {
			int s = findNodeIndex(f); // индекс вершины фром
			int e = findNodeIndex(t); // индекс вершины то
			int InLabelS = graphNodes[s].label; // label  по индексу фром
			int InLabelE = graphNodes[e].label; // label по индексу То
			int Row = labelPos[InLabelS]; // ищем позицию индекс
			int Col = labelPos[InLabelE];
			MatrixWeight[Row][Col] += graphEdges[i].weight;
			MatrixWeight[Col][Row] += graphEdges[i].weight;
			
		}
	}

	for (int k = 0; k < graphArcs.size(); k++) {
		int f = graphArcs[k].ArcFrom;
		int t = graphArcs[k].ArcTo;
		if (graphArcs[k].activeArc) {
			int fr = findNodeIndex(f);
			int to = findNodeIndex(t);
			int Row = labelPos[graphNodes[fr].label];
			int Col = labelPos[graphNodes[to].label];
			MatrixWeight[Col][Row] += graphArcs[k].weightA;
		}
	}

	for (int k = 0; k < loops.size(); k++) {
		int f = loops[k].idLoop;
		if (loops[k].activeLoop) {
			int fr = findNodeIndex(f);
			int Row = labelPos[graphNodes[fr].label];
			MatrixWeight[Row][Row] += loops[k].weightL;
		}
	}

}

float hmW = 300; float wmW = 300;
RectangleShape RecW(Vector2f(300, 300));
RectangleShape SoxranitW(Vector2f(290, 30));
RectangleShape ZakritW(Vector2f(30, 30));
RectangleShape Zakrit1W(Vector2f(5, 25));
RectangleShape Zakrit2W(Vector2f(5, 25));
float matXW = 1200; float matYW = 500;
float lastXW, lastYW;
bool draggingMatrixW = false, NewColorSoxranitMW = false, NewColorSoxranitW = false, NewColorSoxranitWMax = false, NewColorSoxranitWS = false;
float posXMin, posYMin, WMin, HMin;
float posXMax, posYMax, WMax, HMax;
float posXSum, posYSum, WSum, HSum;

void PrintMatrixWeight(RenderWindow& window) {
	buildMatrixWeight();
	if (MAX) buildMaxMatrixWeight();
	else if (MIN) buildMinMatrixWeight();
	else if (SUM) buildSumMatrixWeight();

		float StX = 1200; int StY = 410;
		float x = 25.0f;
		int n = static_cast<int> (graphNodes.size());

		float cell = 50.0f;
		float nw = n * cell + 50;
		float nh = n * cell + 50;

		float w = max(nw, 300.0f);
		float h = max(nh, 300.0f);
		hmW = h; wmW = w;
		RectangleShape RecW(Vector2f(h, w));
		RecW.setFillColor(fon);
		RecW.setPosition(matXW, matYW);
		RecW.setOutlineThickness(10);
		RecW.setOutlineColor(obvodka);
		window.draw(RecW);

		RectangleShape SoxranitW(Vector2f(wmW, 30));
		if (NewColorSoxranitW) SoxranitW.setFillColor(vud);
		else SoxranitW.setFillColor(fon);
		SoxranitW.setPosition(matXW - 10, matYW - 40);
		window.draw(SoxranitW);

		ZakritW.setFillColor(obvodka);
		ZakritW.setPosition(matXW + w - 20, matYW - 40);
		window.draw(ZakritW);

		Zakrit1W.setFillColor(Color(68, 73, 219));
		Zakrit1W.setPosition(matXW + w - 2, matYW - 36);
		Zakrit1W.setRotation(45);
		window.draw(Zakrit1W);

		Zakrit2W.setFillColor(Color(68, 73, 219));
		Zakrit2W.setPosition(matXW + w + 5, matYW - 19);
		Zakrit2W.setRotation(129);
		window.draw(Zakrit2W);

		Font font;
		font.loadFromFile("C:/Windows/Fonts/Arial.ttf");
		Text T1, T2, tg, tv, tm;

		for (int g = 0; g < graphNodes.size(); g++) {
			tg.setFont(font);
			tg.setString(to_string(labels[g].Label));
			tg.setPosition(cell + 5 + matXW + g * cell, matYW);
			tg.setCharacterSize(20);
			//textv.setCharacterSize(min(21.0f, 300.0f / graphNodes.size()));
			tg.setFillColor(Color(143, 199, 171));
			window.draw(tg);
		}

		for (int v = 0; v < graphNodes.size(); v++) {
			tv.setFont(font);
			tv.setString(to_string(labels[v].Label));
			tv.setPosition(matXW + 10, matYW + v * cell + cell + 10);
			tv.setCharacterSize(20);
			tv.setFillColor(Color(143, 199, 171));
			window.draw(tv);
		}

		for (int i = 0; i < graphNodes.size(); i++) {
			for (int j = 0; j < graphNodes.size(); j++) {
				string t;
				if (MatrixWeight[i][j] == 10000) t = "0.0";
				else {
					t = to_string(MatrixWeight[i][j]);
					size_t end = t.find_last_not_of('0');
					if (end != std::string::npos) {
						t.erase(end + 1);
					}
					else {
						t.clear(); // если строка состоит только из нулей
					}
				}
				if (t.length() > 4) {
					t.erase(4);
				}
				if (t.back() == '.') t += '0';
				T1.setFont(font);
				T1.setString(t);
				T1.setPosition(matXW + (j + 1) * cell + 10, matYW + (i + 1) * cell + 10);
				T1.setCharacterSize(20);
				T1.setFillColor(Color::Black);
				window.draw(T1);
			}
		}

		T2.setFont(font);
		T2.setString(L"Сохранить");
		T2.setPosition(matXW + 10, matYW - 40);
		T2.setCharacterSize(25);
		T2.setFillColor(Color(68, 164, 219));
		window.draw(T2);

		Text tmw, tmax, tmaxw, ts, tsw;
		posXMin = matXW - 10; posYMin = matYW + hmW + 10; WMin = wmW / 2 + 10; HMin = 50;
		RectangleShape MinWeight(Vector2f(WMin, HMin));
		MinWeight.setPosition(posXMin, posYMin);
		if (NewColorSoxranitMW) MinWeight.setFillColor(vud);
		else MinWeight.setFillColor(fon);
		window.draw(MinWeight);
		tm.setFont(font);	tm.setString(L"Минимальный");	tm.setPosition(matXW - 10, matYW + hmW + 10);	tm.setCharacterSize(23);
		tm.setFillColor(Color(68, 164, 219));
		window.draw(tm);
		tmw.setFont(font);	tmw.setString(L"вес");	tmw.setPosition(matXW + 40, matYW + hmW + 30);	tmw.setCharacterSize(23);
		tmw.setFillColor(Color(68, 164, 219));	window.draw(tmw);

		WMax = wmW / 2 + 10; HMax = 50; posXMax = matXW + WMax - 10 ; posYMax = matYW + hmW + 10;
		RectangleShape MaxWeight(Vector2f(WMax, HMax));
		MaxWeight.setPosition(posXMax, posYMax);
		if (NewColorSoxranitWMax) MaxWeight.setFillColor(vud);
		else MaxWeight.setFillColor(fon);
		window.draw(MaxWeight);
		tmax.setFont(font);	tmax.setString(L"Максимальный");	tmax.setPosition(posXMax, posYMax);
		tmax.setCharacterSize(23);	tmax.setFillColor(Color(68, 164, 219));	window.draw(tmax);
		tmaxw.setFont(font);	tmaxw.setString(L"вес");	tmaxw.setPosition(posXMax, posYMax + 20);	tmaxw.setCharacterSize(23);
		tmaxw.setFillColor(Color(68, 164, 219));	window.draw(tmaxw);
		
		WSum = wmW / 2 + 10; HSum = 50; posXSum = matXW + WSum/2 - 10; posYSum = matYW + HSum*2;
		RectangleShape SumWeight(Vector2f(WSum, HSum));
		posXSum = matXW + WSum / 2; posYSum = matYW + hmW + HSum + 10; WSum = wmW / 2 + 10; HSum = 50;
		SumWeight.setPosition(posXSum, posYSum);
		if (NewColorSoxranitWS) SumWeight.setFillColor(vud);
		else SumWeight.setFillColor(fon);
		window.draw(SumWeight);
		ts.setFont(font);	ts.setString(L"Сумма");	ts.setPosition(posXSum, posYSum);
		ts.setCharacterSize(23);	ts.setFillColor(Color(68, 164, 219));	window.draw(ts);
		tsw.setFont(font);	tsw.setString(L"весов");	tsw.setPosition(posXSum, posYSum + 20);	tsw.setCharacterSize(23);
		tsw.setFillColor(Color(68, 164, 219));	window.draw(tsw);
}

bool getMatrixW(float mx, float my) {
	if (mx >= matXW && mx <= matXW + wmW && my >= matYW && my <= matYW + hmW) return true;
	else return false;
}

void Matrix_Weight() {
	buildMatrixWeight();
	ofstream WMatrix("MatrixWeight.txt");
	int n = static_cast<int>(graphNodes.size());
	if (WMatrix) {
		for (int i = 0; i < n; i++) {
			for (int j = 0; j < n; j++) {
				WMatrix << MatrixWeight[i][j] << " ";
			}
			WMatrix << endl;
		}
	}
	WMatrix.close();
}

void Matrix_Weight_Min() {
	buildMinMatrixWeight();
	ofstream WMatrix("MatrixWeightMin.txt");
	int n = static_cast<int>(graphNodes.size());
	if (WMatrix) {
		for (int i = 0; i < n; i++) {
			for (int j = 0; j < n; j++) {
				if (MatrixWeight[i][j] == 10000) {
					WMatrix << setw(6) << "0";
				}
				else WMatrix << setw(6) << MatrixWeight[i][j];
			}
			WMatrix << endl;
		}
	}
	WMatrix.close();
}

void Matrix_Weight_Max() {
	buildMaxMatrixWeight();
	ofstream WMatrix("MatrixWeightMax.txt");
	int n = static_cast<int>(graphNodes.size());
	if (WMatrix) {
		for (int i = 0; i < n; i++) {
			for (int j = 0; j < n; j++) {
				WMatrix << setw(6) << " " << MatrixWeight[i][j];
			}
			WMatrix << endl;
		}
	}
	WMatrix.close();
}

void Matrix_Weight_Sum() {
	buildSumMatrixWeight();
	ofstream WMatrix("MatrixWeightSum.txt");
	int n = static_cast<int>(graphNodes.size());
	if (WMatrix) {
		for (int i = 0; i < n; i++) {
			for (int j = 0; j < n; j++) {
				WMatrix << setw(6) << " " << MatrixWeight[i][j];
			}
			WMatrix << endl;
		}
	}
	WMatrix.close();
}

//-------------------------------------------------Веса--------------------------------------------
void ris(RenderWindow& window) {
	if (selectedWeightEdge < 0 || selectedWeightEdge >= graphEdges.size()) {
		return;
	}
	Font font;
	font.loadFromFile("C:/Windows/Fonts/Arial.ttf");
	RectangleShape cellWeight(Vector2f(50.0f, 30.0f));

	float wei = graphEdges[selectedWeightEdge].weight;
	float rx = graphEdges[selectedWeightEdge].rombX;
	float ry = graphEdges[selectedWeightEdge].rombY;
	cellWeight.setPosition(rx + 8, ry + 8); cellWeight.setFillColor(Color(201, 255, 228));
	cellWeight.setOutlineThickness(2.0f); cellWeight.setOutlineColor(Color(102, 204, 153));
	window.draw(cellWeight);

	Text t;
	t.setFont(font); t.setCharacterSize(20); t.setPosition(rx+10, ry+8); t.setFillColor(Color::Black); 
	t.setString(weightInputString);
	window.draw(t);
}

void risArc(RenderWindow& window) {
	if (selectedWeightArc < 0 || selectedWeightArc >= graphArcs.size()) {
		return;
	}
	Font font;
	font.loadFromFile("C:/Windows/Fonts/Arial.ttf");
	RectangleShape cellWeight(Vector2f(50.0f, 30.0f));

	float wei = graphArcs[selectedWeightArc].weightA;
	float rx = graphArcs[selectedWeightArc].rx;
	float ry = graphArcs[selectedWeightArc].ry;
	cellWeight.setPosition(rx + 8, ry + 8); cellWeight.setFillColor(Color(201, 255, 228));
	cellWeight.setOutlineThickness(2.0f); cellWeight.setOutlineColor(Color(102, 204, 153));
	window.draw(cellWeight);

	Text t;
	t.setFont(font); t.setCharacterSize(20); t.setPosition(rx + 10, ry + 8); t.setFillColor(Color::Black);
	t.setString(weightInputStringArc);
	window.draw(t);
}

void risLoop(RenderWindow& window) {
	if (selectedWeightLoop < 0 || selectedWeightLoop >= loops.size()) {
		return;
	}
	Font font;
	font.loadFromFile("C:/Windows/Fonts/Arial.ttf");
	RectangleShape cellWeight(Vector2f(50.0f, 30.0f));

	float wei = loops[selectedWeightLoop].weightL;
	float rx = loops[selectedWeightLoop].rx;
	float ry = loops[selectedWeightLoop].ry;
	cellWeight.setPosition(rx + 8, ry + 8); cellWeight.setFillColor(Color(201, 255, 228));
	cellWeight.setOutlineThickness(2.0f); cellWeight.setOutlineColor(Color(102, 204, 153));
	window.draw(cellWeight);

	Text t;
	t.setFont(font); t.setCharacterSize(20); t.setPosition(rx + 10, ry + 8); t.setFillColor(Color::Black);
	t.setString(weightInputStringLoop);
	window.draw(t);
}

//------------------------------------Степени вершин----------------------------------------
int retDegNode(int id) {
	int deg = 0;
	for (int i = 0; i < graphEdges.size(); i++) {
		if (graphEdges[i].idFrom == id) deg++;
		if (graphEdges[i].idTo == id) deg++;
	}
	for (int j = 0; j < loops.size(); j++) {
		if (loops[j].idLoop == id) deg++;
	}
	return deg;
}

int retDegNodeArcPlus(int id) { // входит
	int deg = 0;
	for (int i = 0; i < graphArcs.size(); i++) {
		if (graphArcs[i].ArcTo == id) deg++;
	}
	return deg;
}

int retDegNodeArcMinus(int id) { // выходит
	int deg = 0;
	for (int i = 0; i < graphArcs.size(); i++) {
		if (graphArcs[i].ArcFrom == id) deg++;
	}
	return deg;
}

float hmD = 300; float wmD = 480;
float matXD = 1200; float matYD = 410;
float lastXD, lastYD;
bool draggingMatrixD = false, NewColorSoxranitD = false;
RectangleShape RecD(Vector2f(300, 300));
RectangleShape ZakritD(Vector2f(30, 30));
RectangleShape Zakrit1D(Vector2f(5, 25));
RectangleShape Zakrit2D(Vector2f(5, 25));
void DegreeNodeMatrix(RenderWindow& window) {
	float x = 25.0f;
	int n = static_cast<int>(graphNodes.size());

	float cell = 35.0f;
	float nw = n * cell + 50;
	float nh = n * cell + 50;

	
	float h = max(nh, 300.0f);
	hmD = h;
	RectangleShape RecD(Vector2f(wmD, h));
	RecD.setFillColor(fon);
	RecD.setPosition(matXD, matYD);
	RecD.setOutlineThickness(10);
	RecD.setOutlineColor(obvodka);
	window.draw(RecD);

	RectangleShape SoxranitD(Vector2f(wmD - 10, 30));
	if (NewColorSoxranitD) SoxranitD.setFillColor(vud);
	else SoxranitD.setFillColor(fon);
	SoxranitD.setPosition(matXD - 10, matYD - 40);
	window.draw(SoxranitD);

	ZakritD.setFillColor(obvodka);
	ZakritD.setPosition(matXD + wmD - 20, matYD - 40);
	window.draw(ZakritD);

	Zakrit1D.setFillColor(Color(68, 73, 219));
	Zakrit1D.setPosition(matXD + wmD - 2, matYD - 36);
	Zakrit1D.setRotation(45);
	window.draw(Zakrit1D);

	Zakrit2D.setFillColor(Color(68, 73, 219));
	Zakrit2D.setPosition(matXD + wmD + 5, matYD - 19);
	Zakrit2D.setRotation(129);
	window.draw(Zakrit2D);

	Font font;
	font.loadFromFile("C:/Windows/Fonts/Arial.ttf");
	Text T1, T2, tg, tg1, tg2, tg3;
	Text t1, t2, t3, t4;
	Text tm1, tm2, tm3, tm4;
	for (int i = 0; i < n; i++) {
		tg.setFont(font);
		int d = retDegNode(graphNodes[i].id);
		string t = to_string(d);
		tg.setString("deg(");
		tg.setPosition(matXD + 10, matYD + (i)*cell + 10);
		tg.setCharacterSize(25);
		tg.setFillColor(Color(68, 164, 219));
		window.draw(tg);
		tg1.setFont(font);
		tg1.setString(to_string(labels[i].Label));
		tg1.setPosition(matXD + 60, matYD + (i)*cell + 10);
		tg1.setCharacterSize(25);
		tg1.setFillColor(Color(68, 164, 219));
		window.draw(tg1);
		tg2.setFont(font);
		tg2.setString(") = ");
		tg2.setPosition(matXD + 90, matYD + (i)*cell + 10);
		tg2.setCharacterSize(25);
		tg2.setFillColor(Color(68, 164, 219));
		window.draw(tg2);
		tg3.setFont(font);
		tg3.setString(to_string(d));
		tg3.setPosition(matXD + 125, matYD + (i)*cell + 10);
		tg3.setCharacterSize(25);
		tg3.setFillColor(Color(68, 164, 219));
		window.draw(tg3);

		int dp = retDegNodeArcPlus(graphNodes[i].id);
		t1.setFont(font);
		t1.setString("deg-(");
		t1.setPosition(matXD + 160, matYD + (i)*cell + 10);
		t1.setCharacterSize(25);
        t1.setFillColor(Color(68, 164, 219));
		window.draw(t1);
		t2.setFont(font);
		t2.setString(to_string(labels[i].Label));
		t2.setPosition(matXD + 225, matYD + (i)*cell + 10);
		t2.setCharacterSize(25);
		t2.setFillColor(Color(68, 164, 219));
		window.draw(t2);
		t3.setFont(font);
		t3.setString(") = ");
		t3.setPosition(matXD + 255, matYD + (i)*cell + 10);
		t3.setCharacterSize(25);
		t3.setFillColor(Color(68, 164, 219));
		window.draw(t3);
		t4.setFont(font);
		t4.setString(to_string(dp));
		t4.setPosition(matXD + 290, matYD + (i)*cell + 10);
		t4.setCharacterSize(25);
		t4.setFillColor(Color(68, 164, 219));
		window.draw(t4);

		int dm = retDegNodeArcMinus(graphNodes[i].id);
		tm1.setFont(font);
		tm1.setString("deg+(");
		tm1.setPosition(matXD + 320, matYD + (i)*cell + 10);
		tm1.setCharacterSize(25);
		tm1.setFillColor(Color(68, 164, 219));
		window.draw(tm1);
		tm2.setFont(font);
		tm2.setString(to_string(labels[i].Label));
		tm2.setPosition(matXD + 385, matYD + (i)*cell + 10);
		tm2.setCharacterSize(25);
		tm2.setFillColor(Color(68, 164, 219));
		window.draw(tm2);
		tm3.setFont(font);
		tm3.setString(") = ");
		tm3.setPosition(matXD + 410, matYD + (i)*cell + 10);
		tm3.setCharacterSize(25);
		tm3.setFillColor(Color(68, 164, 219));
		window.draw(tm3);
		t4.setFont(font);
		t4.setString(to_string(dm));
		t4.setPosition(matXD + 450, matYD + (i)*cell + 10);
		t4.setCharacterSize(25);
		t4.setFillColor(Color(68, 164, 219));
		window.draw(t4);
	}
}

bool getMatrixD(float mx, float my) {
	if (mx >= matXD && mx <= matXD + wmD && my >= matYD && my <= matYD + hmD) return true;
	else return false;
}

#endif

/*#ifndef GRAPH_H
#define GRAPH_H

#include <SFML/Graphics.hpp>
#include <vector>
#include <cmath>
using namespace sf;
using namespace std;

struct GraphNode {
	int id;  int x; int y;
};

struct GraphEdge {
	int from; // откуда исходит ребро
	int to; // куда идет ребро
	bool active; // есть ли ход
	int bezierOffset;
};

vector<GraphNode> graphNodes;
vector <GraphEdge> graphEdges;

vector<vector<int>> matrix;
void buildAdjacencyMatrix() {
	int n = graphNodes.size();
	matrix.clear();
	matrix.resize(n, vector<int>(n, 0));
	for (int i = 0; i < graphEdges.size(); i++) {
		if (graphEdges[i].active) {
			int s = graphEdges[i].from;
			int e = graphEdges[i].to;
			matrix[s][e] = 1;
			matrix[e][s] = 1;
		}
	}
}

void addNode(int x, int y) {
	GraphNode node;
	node.id = graphNodes.size();
	node.x = x;
	node.y = y;
	graphNodes.push_back(node);
	buildAdjacencyMatrix();
}

int selectedNode = -1;
void addEdge(int from, int to) {
	GraphEdge edge;
	edge.from = from; //индекс первого узла (откуда ребро)
	edge.to = to; // индекс второго узла (куда ребро)
	edge.active = true;
	edge.bezierOffset = 0;
	graphEdges.push_back(edge);
	buildAdjacencyMatrix();
}

int getNodeAtPosition(int x, int y) {
	for (int i = 0; i < graphNodes.size(); i++) {
		int pos_x = graphNodes[i].x;
		int pos_y = graphNodes[i].y;

		int dist = pow((pow((x - pos_x), 2) + pow((y - pos_y), 2)), 0.5);
		if (dist < 10) {
			return i;
		}
	}
	return -1;
}

void drawNodes(RenderWindow& window) {
	Font font;
	font.loadFromFile("C:/Windows/Fonts/Arial.ttf");
	// рисуем вершины
	for (int i = 0; i < graphNodes.size(); i++) {
		if (graphNodes[i].x <= 1350) {
			int radius = 10;
			CircleShape circle(radius);
			circle.setPosition(graphNodes[i].x - radius, graphNodes[i].y - radius);
			circle.setFillColor(Color(9, 13, 143));

			Text text;
			text.setFont(font);
			text.setString(to_string(i+1));
			text.setPosition(graphNodes[i].x - 34, graphNodes[i].y - 15);
			text.setCharacterSize(21);
			text.setFillColor(Color(9, 13, 143));

			window.draw(text);
			window.draw(circle);
		}
	}
}

int selectededge = -1;
int getEdgeAtPosition(int x, int y) {
	for (int i = 0; i < graphEdges.size(); i++) {
		float x1 = graphNodes[graphEdges[i].from].x;
		float y1 = graphNodes[graphEdges[i].from].y;
		float x2 = graphNodes[graphEdges[i].to].x;
		float y2 = graphNodes[graphEdges[i].to].y;

		float midx = (x1 + x2) / 2;
		float midy = (y1 + y2) / 2;
		/*float dx = x2 - x1;
		float dy = y2 - y1;
		float perpx = -dy;
		float perpy = dx;
		float offset = graphEdges[i].bezierOffset;
		float ctrlX = midx + perpx * offset / 500.0;
		float ctrlY = midy + perpy * offset / 500.0;
		if (i == selectededge) {
			int distr = pow((pow((x - midx), 2) + pow((y - midy), 2)), 0.5);
			if (distr < 12) {
				return i;
			}
		}
	}
	return -1;
}

void drawEdges(RenderWindow& window) {
	for (int i = 0; i < graphEdges.size(); i++) {
		if (graphEdges[i].active) {
			float x1 = graphNodes[graphEdges[i].from].x;
			float y1 = graphNodes[graphEdges[i].from].y;
			float x2 = graphNodes[graphEdges[i].to].x;
			float y2 = graphNodes[graphEdges[i].to].y;

			float midx = (x1 + x2) / 2;
			float midy = (y1 + y2) / 2;
			float dx = x2 - x1;
			float dy = y2 - y1;
			float perpx = -dy;
			float perpy = dx;
			// ПРОСТО: контрольная точка смещается по Y
			float offset = graphEdges[i].bezierOffset;
			float ctrlX = midx;  // X не меняется
			float ctrlY = midy + offset / 10.0f;  // Y зависит от offset

			VertexArray line(LinesStrip, 0);
			for (int t = 0; t <= 60; t++) {
				float dt = t / 60.0f;
				float x = (1 - dt) * (1 - dt) * x1 + 2 * (1 - dt) * dt * ctrlX + dt * dt * x2;
				float y = (1 - dt) * (1 - dt) * y1 + 2 * (1 - dt) * dt * ctrlY + dt * dt * y2;
				line.append(Vertex(Vector2f(x, y), Color::Black));
			}
			
			RectangleShape romb(Vector2f(8.0f, 8.0f));
			romb.setPosition(midx - 4, midy - 4);
			romb.setRotation(45.0f);
			romb.setFillColor(Color::Green);
			window.draw(line);
			window.draw(romb);
		}
	}
}

void printMatrix(RenderWindow& window) {
	int n = graphNodes.size();
	int stX = 1400;
	int stY = 50;
	float cell_size = min(40.0f, 500.0f/graphNodes.size());
	int matrix_size = n * cell_size;

	if (matrix.size() < n || (n > 0 && matrix[0].size() < n)) {
		buildAdjacencyMatrix();  // перестрой матрицу
	}

	for (int i = 0; i < n; i++) {
		for (int j = 0; j < n; j++) {
			RectangleShape cell(Vector2f(cell_size-1, cell_size-1));
			cell.setPosition(stX + j * cell_size, stY + i * cell_size);
			if (matrix[i][j] == 1) {
				cell.setFillColor(Color(207, 255, 223));
			}
			else cell.setFillColor(Color(223, 224, 242));
			window.draw(cell);
		}
	}

	for (int i = 0; i <= n; i++) {
		VertexArray lineV(Lines, 2);
		lineV[0].position = (Vector2f(stX+i*cell_size, stY));
		lineV[0].color = Color::Black;
		lineV[1].position = (Vector2f(stX+i*cell_size, stY + matrix_size));
		lineV[1].color = Color::Black;
		window.draw(lineV);
	}

	for (int i = 0; i <= n; i++) {
		VertexArray lineG(Lines, 2);
		lineG[0].position = (Vector2f(stX, stY+i*cell_size));
		lineG[0].color = Color::Black;
		lineG[1].position = (Vector2f(stX + matrix_size, stY+i*cell_size));
		lineG[1].color = Color::Black;
		window.draw(lineG);
	}

	Font font;
	font.loadFromFile("C:/Windows/Fonts/Arial.ttf");
	for (int i = 1; i <= n; i++) {
		VertexArray v(Lines, 2);
		v[0].position = (Vector2f(stX + i * cell_size-cell_size, stY-cell_size));
		v[0].color = Color::Black;
		v[1].position = (Vector2f(stX + i * cell_size-cell_size, stY + cell_size));
		v[1].color = Color::Black;
		Text textv;
		textv.setFont(font);
		textv.setString(to_string(i));
		textv.setPosition(stX + i * cell_size + 3 - cell_size, stY + 5 - cell_size);
		textv.setCharacterSize(min(21.0f, 300.0f / graphNodes.size()));
		textv.setFillColor(Color(9, 13, 143));
		window.draw(v);
		window.draw(textv);
	}
	
	for (int i = 1; i <= n; i++) {
		VertexArray g(Lines, 2);
		g[0].position = (Vector2f(stX-cell_size, stY + i * cell_size - cell_size));
		g[0].color = Color::Black;
		g[1].position = (Vector2f(stX + cell_size, stY + i * cell_size-cell_size));
		g[1].color = Color::Black;
		Text textg;
		textg.setFont(font);
		textg.setString(to_string(i));
		textg.setPosition(stX + 5-cell_size, stY + i*cell_size+3 - cell_size);
		textg.setCharacterSize(min(21.0f, 300.0f/graphNodes.size()));
		textg.setFillColor(Color(9, 13, 143));
		window.draw(textg);
		window.draw(g);
	}
}
#endif*/
