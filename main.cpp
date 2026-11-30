#include <SFML/Graphics.hpp>
#include "Gr.h"
#include <iostream>
using namespace sf;
using namespace std;
const float pixel_size = 30;
const int WIGHT = 1900;
const int HIGHT = 1100;
const int WIGHT_SET = 1350;
bool AN = false, DN = false, AE = false, DE = false, AL = false, DL = false, AA = false, DA = false, MA = false, CM = false, MI = false,
CI = false, MW = false, DELGR = false, cellDELDR = false, DegN = false;
bool SHOWADDNODE = false, SHOWDELLNODE = false, SHOWADDEDGE = false, SHOWDELLEDGE = false, SHOWADDLOOP = false, SHOWDELLLOOP = false,
SHOWADDARC = false, SHOWDELLARC = false, SHOWDEGREENODE = false;

bool isClickOnMatrix(float x, float y) {
    if (MA && x >= matX && x <= matX + wm && y >= matY-40 && y <= matY + hm) return true;
    if (MI && x >= matXin && x <= matXin + wmi && y >= matYin-40 && y <= matYin + hmi) return true;
    if (MW && x >= matXW && x <= matXW + wmW && y >= matYW-40 && y <= matYW + hmW + 100) return true;
    if (DegN && x >= matXD && x <= matXD + wmD && y >= matYD - 40 && y <= matYD + hmD) return true;
    return false;
}

int main()
{
    RenderWindow window(VideoMode(WIGHT, HIGHT), "SFML works!");
    VertexArray lines(Lines, 90);
    for (int i = 0; i < 45; i++) {
        lines[i * 2].position = (Vector2f(i * pixel_size, 0));
        lines[i * 2].color = Color(211, 212, 229);
        lines[i * 2 + 1].position = (Vector2f(i * pixel_size, HIGHT));
        lines[i * 2 + 1].color = Color(211, 212, 229);
    }

    VertexArray lines_gor(Lines, 90);
    for (int i = 0; i < 45; i++) {
        lines_gor[i * 2].position = (Vector2f(0, i * pixel_size));
        lines_gor[i * 2].color = Color(211, 212, 229);
        lines_gor[i * 2 + 1].position = (Vector2f(WIGHT_SET, i * pixel_size));
        lines_gor[i * 2 + 1].color = Color(211, 212, 229);
    }

    bool dragging = false, draggingArc = false, draggingNode = false, draggingLoop = false;
    int clickedLoop = -1;
    float height = 50, weight = 200;
    
    RectangleShape cellL(Vector2f(weight, height)); cellL.setFillColor(Color(0, 0, 0, 0));

    RectangleShape cellAN(Vector2f(weight, height));
    RectangleShape cellDN(Vector2f(weight, height));
    RectangleShape cellAE(Vector2f(weight, height));
    RectangleShape cellDE(Vector2f(weight, height));
    RectangleShape cellAL(Vector2f(weight, height));
    RectangleShape cellDL(Vector2f(weight, height));
    RectangleShape cellAA(Vector2f(weight, height));
    RectangleShape cellDA(Vector2f(weight, height));

    RectangleShape cellM(Vector2f(weight*2, height/2+10));
    RectangleShape cellMI(Vector2f(weight*2, height / 2 + 10));
    RectangleShape cellMW(Vector2f(weight * 2, height / 2 + 10));
    RectangleShape cellDG(Vector2f(weight * 2, height / 2 + 10));
    RectangleShape cellDegree(Vector2f(weight * 2, height / 2 + 10));
    RectangleShape C(Vector2f(50, 50));
    Font font;
    font.loadFromFile("C:/Windows/Fonts/Arial.ttf");
    while (window.isOpen())
    {
        sf::Event event;
        while (window.pollEvent(event))
        {
            if (event.type == Event::Closed)
                window.close();

            if (event.type == Event::MouseButtonPressed) {
                if (event.mouseButton.button == Mouse::Left) {
                    // -------------------------------------добавить вершину-----------------------------------
                    if (event.mouseButton.x >= 1400 && event.mouseButton.x <= 1600 && event.mouseButton.y >= 50 && event.mouseButton.y <= 100) {
                        cellAN.setPosition(1400, 50); cellAN.setFillColor(Color(204, 227, 252, 0));
                        cellAN.setOutlineThickness(10.0f); cellAN.setOutlineColor(Color(136, 157, 235, 120));
                        AN = true; DN = false; AE = false; DE = false; AL = false; DL = false; AA = false; DA = false; DELGR = false;
                        SHOWADDNODE = true; SHOWDELLNODE = false; SHOWADDEDGE = false; SHOWDELLEDGE = false; SHOWADDLOOP = false;
                        SHOWDELLLOOP = false; SHOWADDARC = false; SHOWDELLARC = false;
                    }
                    if (AN && event.mouseButton.x <= 1350 && !isClickOnMatrix(static_cast<float>(event.mouseButton.x), static_cast<float>(event.mouseButton.y))) {
                        float mouse_x = static_cast<float>(event.mouseButton.x);
                        float mouse_y = static_cast<float>(event.mouseButton.y);
                        int clickedNode = getNodeAtPosition(mouse_x, mouse_y);
                        int n = findLabel(clickedNode);
                        if (clickedNode == -1) addNode(mouse_x, mouse_y, n);

                        selectedNode = -1;
                        selectedArc = -1;
                    }
                    // ----------------------------------------удалить вершину------------------------------------------
                    if (event.mouseButton.x >= 1650 && event.mouseButton.x <= 1850 && event.mouseButton.y >= 50 && event.mouseButton.y <= 100 ) {
                        cellDN.setPosition(1650, 50); cellDN.setFillColor(Color(204, 227, 252, 0));
                        cellDN.setOutlineThickness(10.0f); cellDN.setOutlineColor(Color(136, 157, 235, 120));
                        AN = false; DN = true; AE = false; DE = false; AL = false; DL = false; AA = false; DA = false; DELGR = false;
                        SHOWADDNODE = false; SHOWDELLNODE = true; SHOWADDEDGE = false; SHOWDELLEDGE = false; SHOWADDLOOP = false;
                        SHOWDELLLOOP = false; SHOWADDARC = false; SHOWDELLARC = false;
                    }
                    if (DN && event.mouseButton.x <= 1350 && 
                        !isClickOnMatrix(static_cast<float>(event.mouseButton.x), static_cast<float>(event.mouseButton.y))) {
                        float mouse_x = static_cast<float>(event.mouseButton.x);
                        float mouse_y = static_cast<float>(event.mouseButton.y);
                        int clickedNode = getNodeAtPosition(mouse_x, mouse_y);

                        if (clickedNode != -1) {
                            bool t = false;
                            int nodeId = graphNodes[clickedNode].id;
                            for (int i = 0; i < graphEdges.size(); i++) {
                                if (graphEdges[i].idFrom == nodeId or graphEdges[i].idTo == nodeId) {
                                    if (graphEdges[i].active) {
                                        deleteEdge(graphEdges[i].rombX, graphEdges[i].rombY);
                                        t = true;
                                        i--;
                                    }
                                }
                            }
                            for (int j = 0; j < loops.size(); j++) {
                                if (loops[j].idLoop == nodeId && loops[j].activeLoop) {                                    
                                    deleteloop(loops[j].rx, loops[j].ry);
                                    t = true;
                                    j--;
                                }
                            }
                            for (int k = 0; k < graphNodes.size(); k++)
                                if (nodeId == graphNodes[k].id) t = true;

                            for (int l = 0; l < graphArcs.size(); l++) {
                                if (graphArcs[l].ArcFrom == nodeId or graphArcs[l].ArcTo == nodeId) {
                                    if (graphArcs[l].activeArc) {
                                        deleteArc(graphArcs[l].rx, graphArcs[l].ry);
                                        t = true;
                                        l--;
                                    }
                                }
                            }

                            if (t) deleteNode(graphNodes[clickedNode].id);
                        }
                    }
                    // ----------------------------------------добавить ребро----------------------------------
                    if (event.mouseButton.x >= 1400 && event.mouseButton.x <= 1600 && event.mouseButton.y >= 140 && event.mouseButton.y <= 190) {
                        cellAE.setPosition(1400, 140); cellAE.setFillColor(Color(204, 227, 252, 0));
                        cellAE.setOutlineThickness(10.0f); cellAE.setOutlineColor(Color(136, 157, 235, 120));
                        AN = false; DN = false; AE = true; DE = false; AL = false; DL = false; AA = false; DA = false; DELGR = false;
                        SHOWADDNODE = false; SHOWDELLNODE = false; SHOWADDEDGE = true; SHOWDELLEDGE = false; SHOWADDLOOP = false;
                        SHOWDELLLOOP = false; SHOWADDARC = false; SHOWDELLARC = false;
                    }
                    if (AE && event.mouseButton.x <= 1350 && !isClickOnMatrix(static_cast<float>(event.mouseButton.x), static_cast<float>(event.mouseButton.y))) {
                        float mouse_x = static_cast<float>(event.mouseButton.x);
                        float mouse_y = static_cast<float>(event.mouseButton.y);
                        int clickedNode = getNodeAtPosition(mouse_x, mouse_y);
                        if (clickedNode != -1) { // попади в узел
                            if (selectedNode == -1) {
                                selectedNode = clickedNode; // первый выбор
                            }
                            else {
                                if (selectedNode != clickedNode) {
                                    int idFrom = graphNodes[selectedNode].id;
                                    int idTo = graphNodes[clickedNode].id;
                                    addEdge(idFrom, idTo);
                                }
                                selectedNode = -1;
                                selectedArc = -1;
                            }
                        }
                    }

                    // --------------------------------------------удалить ребро-----------------------------
                    if (event.mouseButton.x >= 1650 && event.mouseButton.x <= 1850 && event.mouseButton.y >= 140 && event.mouseButton.y <= 190) {
                        cellDE.setPosition(1650, 140); cellDE.setFillColor(Color(204, 227, 252, 0));
                        cellDE.setOutlineThickness(10.0f); cellDE.setOutlineColor(Color(136, 157, 235, 120));
                        AN = false; DN = false; AE = false; DE = true; AL = false; DL = false; AA = false; DA = false; DELGR = false;
                        SHOWADDNODE = false; SHOWDELLNODE = false; SHOWADDEDGE = false; SHOWDELLEDGE = true; SHOWADDLOOP = false;
                        SHOWDELLLOOP = false; SHOWADDARC = false; SHOWDELLARC = false;
                    }
                    if (DE && event.mouseButton.x <= 1350 && !WeightEdge &&
                        !isClickOnMatrix(static_cast<float>(event.mouseButton.x), static_cast<float>(event.mouseButton.y))) {
                        int mouse_x = event.mouseButton.x;
                        int mouse_y = event.mouseButton.y;
                        for (int i = 0; i < graphEdges.size(); i++) {
                            float dx = mouse_x - graphEdges[i].rombX;
                            float dy = mouse_y - graphEdges[i].rombY;
                            float distr = sqrt(dx * dx + dy * dy);
                            if (distr < 10.0) {
                                deleteEdge(graphEdges[i].rombX, graphEdges[i].rombY);
                            }
                        }
                    }

                    // -----------------------------------------------добавить петлю-----------------------------------
                    if (event.mouseButton.x >= 1400 && event.mouseButton.x <= 1600 && event.mouseButton.y >= 230 && event.mouseButton.y <= 280) {
                        cellAL.setPosition(1400, 230); cellAL.setFillColor(Color(204, 227, 252, 0));
                        cellAL.setOutlineThickness(10.0f); cellAL.setOutlineColor(Color(136, 157, 235, 120));
                        AN = false; DN = false; AE = false; DE = false; AL = true; DL = false; AA = false; DA = false; DELGR = false;
                        SHOWADDNODE = false; SHOWDELLNODE = false; SHOWADDEDGE = false; SHOWDELLEDGE = false; SHOWADDLOOP = true;
                        SHOWDELLLOOP = false; SHOWADDARC = false; SHOWDELLARC = false;
                    }
                    if (AL && event.mouseButton.x <= 1350 && !isClickOnMatrix(static_cast<float>(event.mouseButton.x), static_cast<float>(event.mouseButton.y))) {
                        selectedLoopDrag = -1;
                        selectedWeightLoop = -1;
                        float mouse_x = static_cast<float>(event.mouseButton.x);
                        float mouse_y = static_cast<float>(event.mouseButton.y);
                        for (int i = 0; i < graphNodes.size(); i++) {
                            float dx = (mouse_x - graphNodes[i].x);
                            float dy = (mouse_y - graphNodes[i].y);
                            float distr = sqrt(dx * dx + dy * dy);
                            if (distr < 15.0) {
                                addLoop(graphNodes[i].id, true);
                            }
                        }
                    }

                    // ---------------------------------------------------удалить петлю-------------------------
                    if (event.mouseButton.x >= 1650 && event.mouseButton.x <= 1850 && event.mouseButton.y >= 230 && event.mouseButton.y <= 280) {
                        cellDL.setPosition(1650, 230); cellDL.setFillColor(Color(204, 227, 252, 0));
                        cellDL.setOutlineThickness(10.0f); cellDL.setOutlineColor(Color(136, 157, 235, 120));
                        AN = false; DN = false; AE = false; DE = false; AL = false; DL = true; AA = false; DA = false; DELGR = false;
                        SHOWADDNODE = false; SHOWDELLNODE = false; SHOWADDEDGE = false; SHOWDELLEDGE = false; SHOWADDLOOP = false;
                        SHOWDELLLOOP = true; SHOWADDARC = false; SHOWDELLARC = false;
                    }
                    if (DL && event.mouseButton.x <= 1350 &&
                        !isClickOnMatrix(static_cast<float>(event.mouseButton.x), static_cast<float>(event.mouseButton.y))) {
                        float mouse_x = static_cast<float>(event.mouseButton.x);
                        float mouse_y = static_cast<float>(event.mouseButton.y);
                        for (int i = 0; i < loops.size(); i++) {
                            float dx = mouse_x - loops[i].rx;
                            float dy = mouse_y - loops[i].ry - 5;
                            float distr = sqrt(dx * dx + dy * dy);
                            if (distr < 10.0) {
                                deleteloop(loops[i].rx, loops[i].ry);
                                break;
                            }
                        }
                        
                    }
                    
                    // -----------------------------------------------добавить дугу-----------------------------------
                    if (event.mouseButton.x >= 1400 && event.mouseButton.x <= 1600 && event.mouseButton.y >= 320 && event.mouseButton.y <= 370) {
                        cellAA.setPosition(1400, 320); cellAA.setFillColor(Color(204, 227, 252, 0));
                        cellAA.setOutlineThickness(10.0f); cellAA.setOutlineColor(Color(136, 157, 235, 120));

                        AN = false; DN = false; AE = false; DE = false; AL = false; DL = false; AA = true; DA = false; DELGR = false;
                        SHOWADDNODE = false; SHOWDELLNODE = false; SHOWADDEDGE = false; SHOWDELLEDGE = false; SHOWADDLOOP = false;
                        SHOWDELLLOOP = false; SHOWADDARC = true; SHOWDELLARC = false;
                    }
                    if (AA && event.mouseButton.x <= 1350 && !isClickOnMatrix(static_cast<float>(event.mouseButton.x), static_cast<float>(event.mouseButton.y))) {
                        float mouse_x = static_cast<float>(event.mouseButton.x);
                        float mouse_y = static_cast<float>(event.mouseButton.y);
                        int clickedNode = getNodeAtPosition(mouse_x, mouse_y);
                        if (clickedNode != -1) { // попади в узел
                            if (selectedArc == -1) {
                                selectedArc = clickedNode; // первый выбор
                            }
                            else {
                                if (selectedArc >= 0 && selectedArc < graphNodes.size() && clickedNode >= 0 && clickedNode < graphNodes.size()) {
                                    int idFrom = graphNodes[selectedArc].id;
                                    int idTo = graphNodes[clickedNode].id;
                                    if (idFrom != idTo) addArc(idFrom, idTo);
                                }
                                else {
                                    sf::err() << "Ошибка: индекс вершины вне диапазона!" << std::endl;
                                }
                                selectedArc = -1;  
                                selectedNode = -1;
                            }
                            
                        }
                    }

                    // --------------------------------------------удалить дугу----------------------------------------
                    if (event.mouseButton.x >= 1650 && event.mouseButton.x <= 1850 && event.mouseButton.y >= 320 && event.mouseButton.y <= 370) {
                        cellDA.setPosition(1650, 320); cellDA.setFillColor(Color(204, 227, 252, 0));
                        cellDA.setOutlineThickness(10.0f); cellDA.setOutlineColor(Color(136, 157, 235, 120));
                        AN = false; DN = false; AE = false; DE = false; AL = false; DL = false; AA = false; DA = true; DELGR = false;
                        SHOWADDNODE = false; SHOWDELLNODE = false; SHOWADDEDGE = false; SHOWDELLEDGE = false; SHOWADDLOOP = false;
                        SHOWDELLLOOP = false; SHOWADDARC = false; SHOWDELLARC = true;
                    }
                    if (DA && event.mouseButton.x <= 1350 && !WeightArc &&
                        !isClickOnMatrix(static_cast<float>(event.mouseButton.x), static_cast<float>(event.mouseButton.y))) {
                        int mouse_x = event.mouseButton.x;
                        int mouse_y = event.mouseButton.y;
                        for (int i = 0; i < graphArcs.size(); i++) {
                            float dx = mouse_x - graphArcs[i].rx;
                            float dy = mouse_y - graphArcs[i].ry;
                            float distr = sqrt(dx * dx + dy * dy);
                            if (distr < 10.0) {
                                deleteArc(graphArcs[i].rx, graphArcs[i].ry);

                            }
                        }
                    }

                    // ----------------------------------Матрица смежности---------------------------------
                    if (event.mouseButton.x >= 1420 && event.mouseButton.x <= 1820 && event.mouseButton.y >= 410 
                        && event.mouseButton.y <= 445 && !MI && !MW && !DegN) {
                        cellM.setPosition(1420, 410); cellM.setFillColor(Color(204, 227, 252, 0));
                        cellM.setOutlineThickness(10.0f); cellM.setOutlineColor(Color(136, 157, 235, 120));
                        MA = true; CM = true; MI = false;  CI = false; MW = false;
                        //SHOWADDNODE = false; SHOWDELLNODE = false; SHOWADDEDGE = false; SHOWDELLEDGE = false; SHOWADDLOOP = false;
                        // SHOWDELLLOOP = false; SHOWADDARC = false; SHOWDELLARC = false;
                    }
                    int mouse_x_e = event.mouseButton.x;
                    int mouse_y_e = event.mouseButton.y;
                    if (MA) { 
                        if (mouse_x_e >= matX - 10 && mouse_x_e <= matX - 10 + wm && mouse_y_e >= matY - 40 && mouse_y_e <= matY - 10) {                            
                            adjacency_matrix();                            
                        }
                        if (mouse_x_e >= matX + wm - 20 && mouse_x_e <= matX + wm + 10 && mouse_y_e >= matY - 40 && mouse_y_e <= matY - 10) {
                            MA = false; CM = false; MI = false; CI = false; MW = false;                               
                        }
                    }
                    
                    // --------------------------------------Матрица инцидентности----------------------------------
                    if (event.mouseButton.x >= 1420 && event.mouseButton.x <= 1820 && event.mouseButton.y >= 480 
                        && event.mouseButton.y <= 515 && !MA && !MW && !DegN) {
                        cellMI.setPosition(1420, 480); cellMI.setFillColor(Color(204, 227, 252, 0));
                        cellMI.setOutlineThickness(10.0f); cellMI.setOutlineColor(Color(136, 157, 235, 120));
                        MI = true; CI = true; MA = false; CM = false; MW = false;
                        //SHOWADDNODE = false; SHOWDELLNODE = false; SHOWADDEDGE = false; SHOWDELLEDGE = false; SHOWADDLOOP = false;
                        //SHOWDELLLOOP = false; SHOWADDARC = false; SHOWDELLARC = false;
                    }
                    int mouse_xi = event.mouseButton.x;
                    int mouse_yi = event.mouseButton.y;
                    if (MI) {                        
                        if (mouse_xi >= matXin - 10 && mouse_xi <= matXin - 10 + wmi && mouse_yi >= matYin - 40 && mouse_yi <= matYin - 40 + 30) {
                            incidence_matrix();
                        }
                        if (mouse_xi >= matXin + wmi - 20 && mouse_xi <= matXin + wmi + 10 && mouse_yi >= matYin - 40 && mouse_yi <= matYin - 10) {
                            MI = false; CI = false; MA = false; CM = false; MW = false;                            
                        }
                    }

                    // --------------------------------------Матрица весов-------------------------------------------
                    if (event.mouseButton.x >= 1420 && event.mouseButton.x <= 1820 && event.mouseButton.y >= 550 
                        && event.mouseButton.y <= 585 && !MA && !MI && !DegN) {
                        cellMW.setPosition(1420, 550); cellMW.setFillColor(Color(204, 227, 252, 0));
                        cellMW.setOutlineThickness(10.0f); cellMW.setOutlineColor(Color(136, 157, 235, 120));
                        MW = true;  MI = false; CI = false; MA = false; CM = false;
                        //SHOWADDNODE = false; SHOWDELLNODE = false; SHOWADDEDGE = false; SHOWDELLEDGE = false; SHOWADDLOOP = false;
                        //SHOWDELLLOOP = false; SHOWADDARC = false; SHOWDELLARC = false;
                    }
                    int mouse_xw = event.mouseButton.x;
                    int mouse_yw = event.mouseButton.y;
                    if (MW) {                        
                        if (mouse_xw >= matXW - 10 && mouse_xw <= matXW - 10 + wmW && mouse_yw >= matYW - 40 && mouse_yw <= matYW - 40 + 30) {                            
                            if (MIN) Matrix_Weight_Min();
                            else if (MAX) Matrix_Weight_Max();
                            else if (SUM) Matrix_Weight_Sum();
                            else Matrix_Weight();
                        }
                        if (mouse_xw >= matXW + wmW - 20 && mouse_xw <= matXW + wmW + 10 && mouse_yw >= matYW - 40 && mouse_yw <= matYW - 10) {
                            MI = false; CI = false; MA = false; CM = false; MW = false;                            
                        }
                    }


                    //-----------------------------------------Писать вес ребра-------------------------------------------
                    if (event.mouseButton.x <= 1350 && DN == false && DA == false && DL == false) {
                        int mouse_rx = event.mouseButton.x;
                        int mouse_ry = event.mouseButton.y;
                        for (int i = 0; i < graphEdges.size(); i++) {
                            float rx = graphEdges[i].rombX;
                            float ry = graphEdges[i].rombY;
                            float di = sqrt((mouse_rx - rx) * (mouse_rx - rx) + (mouse_ry - ry) * (mouse_ry - ry));
                            if (di < 10) {
                                selectedWeightEdge = i;
                                WeightEdge = true;
                            }
                        }
                        for (int j = 0; j < graphArcs.size(); j++) {
                            float rx = graphArcs[j].rx;
                            float ry = graphArcs[j].ry;
                            float di = sqrt((mouse_rx - rx) * (mouse_rx - rx) + (mouse_ry - ry) * (mouse_ry - ry));
                            if (di < 10) {
                                selectedWeightArc = j;
                                WeightArc = true;
                            }
                        }
                        for (int j = 0; j < loops.size(); j++) {
                            float rx = loops[j].rx;
                            float ry = loops[j].ry;
                            float di = sqrt((mouse_rx - rx) * (mouse_rx - rx) + (mouse_ry - ry) * (mouse_ry - ry));
                            if (di < 10) {
                                selectedWeightLoop = j;
                                WeightLoop = true;
                                
                            }
                        }
                    }
                    int mosx = event.mouseButton.x;
                    int mosy = event.mouseButton.y;
                    if (mosx >= posXMin && mosx <= posXMin + WMin && mosy >= posYMin && mosy <= posYMin + HMin) {
                        MIN = true; MAX = false, SUM = false;
                    }
                    if (mosx >= posXMax && mosx <= posXMax + WMax && mosy >= posYMax && mosy <= posYMax + HMax) {
                        MAX = true; MIN = false, SUM = false;
                    }
                    if (mosx >= posXSum && mosx <= posXSum + WSum && mosy >= posYSum && mosy <= posYSum + HSum) {
                        MAX = false; MIN = false, SUM = true;
                    }

                    //-----------------------------------------Удалить граф----------------------------
                    if (event.mouseButton.x >= 1420 && event.mouseButton.x <= 1820 && event.mouseButton.y >= 690 && event.mouseButton.y <= 725
                        && !MA && !MI && !MW && !DegN) {
                        cellDG.setPosition(1420, 690); cellDG.setFillColor(Color(204, 227, 252, 0));
                        cellDG.setOutlineThickness(10.0f); cellDG.setOutlineColor(Color(136, 157, 235, 120));
                        AN = false; DN = false; AE = false; DE = false; AL = false; DL = false; AA = false; DA = false; DELGR = true;
                        MI = false; CI = false; MA = false; CM = false; MW = false; cellDELDR = true; DegN = false;
                        SHOWADDNODE = false; SHOWDELLNODE = false; SHOWADDEDGE = false; SHOWDELLEDGE = false; SHOWADDLOOP = false;
                        SHOWDELLLOOP = false; SHOWADDARC = false; SHOWDELLARC = false; SHOWDEGREENODE = false;
                    }
                    //----------------------------------------Степени ребер--------------------------------------
                    if (event.mouseButton.x >= 1420 && event.mouseButton.x <= 1820 && event.mouseButton.y >= 620 && event.mouseButton.y <= 655 
                        && !MA && !MI && !MW) {
                        cellDegree.setPosition(1420, 620); cellDegree.setFillColor(Color(204, 227, 252, 0));
                        cellDegree.setOutlineThickness(10.0f); cellDegree.setOutlineColor(Color(136, 157, 235, 120));                        
                        MI = false; CI = false; MA = false; CM = false; MW = false; cellDELDR = false; DegN = true;
                        SHOWDEGREENODE = true;
                                           
                    }
                    int mouse_xd = event.mouseButton.x;
                    int mouse_yd = event.mouseButton.y;
                    if (DegN) {
                        if (mouse_xd >= matXD + wmD - 20 && mouse_xd <= matXD + wmD + 10 && mouse_yd >= matYD - 40 && mouse_yd <= matYD - 10) {
                            MI = false; CI = false; MA = false; CM = false; MW = false; DegN = false; SHOWDEGREENODE = false;
                        }
                    }
                }
            }
            
            if (DELGR) {
                AN = false; DN = false; AE = false; DE = false; AL = false; DL = false; AA = false; DA = false;
                MI = false; CI = false; MA = false; CM = false; MW = false; DegN = false;
                for (int i = 0; i < graphEdges.size(); i++) {
                    if (graphEdges[i].active) {
                        deleteEdge(graphEdges[i].rombX, graphEdges[i].rombY);
                        i--;
                    }
                }
                for (int j = 0; j < loops.size(); j++) {
                    if (loops[j].activeLoop) {                        
                        deleteloop(loops[j].rx, loops[j].ry);
                        j--;
                       
                    }
                }
                for (int l = 0; l < graphArcs.size(); l++) {
                    if (graphArcs[l].activeArc) {
                        deleteArc(graphArcs[l].rx, graphArcs[l].ry);
                        l--;
                    }
                }
                for (int k = 0; k < graphNodes.size(); k++) {
                    deleteNode(graphNodes[k].id);
                    k--;
                }
                selectedLoopDrag = -1;
                selectedWeightLoop = -1;
                selectedLoopDragDrag = -1;
                WeightLoop = false;
                DL = false;
            }
            if (graphArcs.empty() && graphEdges.empty() && graphNodes.empty() && loops.empty()) cellDELDR = false;
            
            int MaxLen = 4;
            if (event.type == sf::Event::KeyPressed) {
                if (WeightEdge && selectedWeightEdge != -1 && DN == false && DA == false && DL == false) {
                    const Keyboard::Key keycode = event.key.code;
                    if (event.key.code >= Keyboard::Num0 && event.key.code <= Keyboard::Num9) {
                        if (weightInputString.length() < MaxLen) {
                            weightInputString += to_string(event.key.code - Keyboard::Num0);
                        }
                    }
                    else if (keycode >= Keyboard::Numpad0 && keycode <= Keyboard::Numpad9) {
                        if (weightInputString.length() < MaxLen) {
                            weightInputString += to_string(event.key.code - Keyboard::Numpad0);
                        }
                    }
                    else if (keycode == Keyboard::Period && weightInputString.find('.') == string::npos) {
                        weightInputString += '.';
                    }
                    else if (keycode == Keyboard::BackSpace && !weightInputString.empty()) {
                        weightInputString.pop_back();
                    }
                    else if (keycode == Keyboard::Enter) {
                        if (!weightInputString.empty()) {
                            graphEdges[selectedWeightEdge].weight = stof(weightInputString);
                        }
                        WeightEdge = false;
                        
                        weightInputString.clear();
                        selectedWeightEdge = -1;
                    }
                }

                if (WeightArc && selectedWeightArc != -1 && DN == false && DA == false && DL == false) {
                    const Keyboard::Key keycode = event.key.code; // нажатая клавиша
                    if (event.key.code >= Keyboard::Num0 && event.key.code <= Keyboard::Num9) {
                        if (weightInputStringArc.length() < MaxLen) {
                            weightInputStringArc += to_string(event.key.code - Keyboard::Num0);
                        }
                    }
                    else if (keycode >= Keyboard::Numpad0 && keycode <= Keyboard::Numpad9) {
                        if (weightInputStringArc.length() < MaxLen) {
                            weightInputStringArc += to_string(event.key.code - Keyboard::Numpad0);
                        }
                    }
                    else if (keycode == Keyboard::Period && weightInputStringArc.find('.') == string::npos) {
                        weightInputStringArc += '.';
                    }
                    else if (keycode == Keyboard::BackSpace && !weightInputStringArc.empty()) {
                        weightInputStringArc.pop_back();
                    }
                    else if (keycode == Keyboard::Enter) {
                        if (!weightInputStringArc.empty()) {
                            graphArcs[selectedWeightArc].weightA = stof(weightInputStringArc);
                        }
                        WeightArc = false;

                        weightInputStringArc.clear();
                        selectedWeightArc = -1;
                    }
                }

                if (WeightLoop&& selectedWeightLoop != -1 && selectedWeightLoop < loops.size() && DN == false && DA == false && DL == false) {
                    if (selectedWeightLoop < 0 || selectedWeightLoop >= loops.size()) {
                        // Индекс невалидный — сбрасываем и выходим
                        WeightLoop = false;
                        selectedWeightLoop = -1;
                        weightInputStringLoop.clear();
                        continue; // или break, если внутри цикла
                    }
                    const Keyboard::Key keycode = event.key.code; // нажатая клавиша
                    if (event.key.code >= Keyboard::Num0 && event.key.code <= Keyboard::Num9) {
                        if (weightInputStringLoop.length() < MaxLen) {
                            weightInputStringLoop += to_string(event.key.code - Keyboard::Num0);
                        }
                    }
                    else if (keycode >= Keyboard::Numpad0 && keycode <= Keyboard::Numpad9) {
                        if (weightInputStringLoop.length() < MaxLen) {
                            weightInputStringLoop += to_string(event.key.code - Keyboard::Numpad0);
                        }
                    }
                    else if (keycode == Keyboard::Period && weightInputStringLoop.find('.') == string::npos) {
                        weightInputStringLoop += '.';
                    }
                    else if (keycode == Keyboard::BackSpace && !weightInputStringLoop.empty()) {
                        weightInputStringLoop.pop_back();
                    }
                    else if (keycode == Keyboard::Enter) {
                        if (!weightInputStringLoop.empty()) {
                            loops[selectedWeightLoop].weightL = stof(weightInputStringLoop);
                        }
                        WeightLoop = false;
                        weightInputStringLoop.clear();
                        selectedWeightLoop = -1;
                        showWeight = true;
                    }
                }
            }

            if (event.type == Event::MouseButtonPressed) {
                if (event.mouseButton.button == Mouse::Right) {
                    float mouse_x_e = static_cast<float>(event.mouseButton.x);
                    float mouse_y_e = static_cast<float>(event.mouseButton.y);

                    int clickedEdge = getEdgeAtPosition(mouse_x_e, mouse_y_e);
                    int clickedArc = getArcAtPosition(mouse_x_e, mouse_y_e);
                    int clickedNodeDrag = getNodeAtPosition(mouse_x_e, mouse_y_e);
                    int clickedLoopDrag = getLoopAtPosition(mouse_x_e, mouse_y_e);
                    int clickedLoopDragDrag = getLoopAtPosition(mouse_x_e, mouse_y_e);
                    draggingMatrix = getMatrixA(mouse_x_e, mouse_y_e);
                    draggingMatrixI = getMatrixI(mouse_x_e, mouse_y_e);
                    draggingMatrixW = getMatrixW(mouse_x_e, mouse_y_e);
                    draggingMatrixD = getMatrixD(mouse_x_e, mouse_y_e);
                    if (draggingMatrix) {
                        lastX = static_cast<float>(mouse_x_e);
                        lastY = static_cast<float>(mouse_y_e);
                    }
                    if (draggingMatrixI) {
                        lastXin = static_cast<float>(mouse_x_e);
                        lastYin = static_cast<float>(mouse_y_e);
                    }
                    if (draggingMatrixW) {
                        lastXW = static_cast<float>(mouse_x_e);
                        lastYW = static_cast<float>(mouse_y_e);
                    }
                    if (draggingMatrixD) {
                        lastXD = static_cast<float>(mouse_x_e);
                        lastYD = static_cast<float>(mouse_y_e);
                    }

                    if (clickedEdge != -1) {
                        selectededge = clickedEdge;
                        dragging = true;
                    }
                    else if (clickedArc != -1) {
                        
                        selectedArcDrag = clickedArc;
                        draggingArc = true;
                    }                                                    
                    else if (clickedNodeDrag != -1) {
                        selectedNodeDrag = clickedNodeDrag;
                        draggingNode = true;
                        lastNodex = mouse_x_e; lastNodey = mouse_y_e;
                    }
                    else if (clickedLoopDrag != -1) {
                        selectedLoopDrag = clickedLoopDrag;
                        draggingLoop = true;
                    }
                    
                }
            }
            
            if (event.type == Event::MouseMoved) {
                if (dragging && selectededge != -1) {
                    float mouse_x_e = static_cast<float>(event.mouseMove.x);
                    float mouse_y_e = static_cast<float>(event.mouseMove.y);

                    if (mouse_x_e <= 1350) {
                        int from = graphEdges[selectededge].idFrom;
                        int to = graphEdges[selectededge].idTo;
                        float offset = graphEdges[selectededge].bezierOffset;

                        int idxFrom = findNodeIndex(from); int idxTo = findNodeIndex(to);
                        float x1 = graphNodes[idxFrom].x;
                        float y1 = graphNodes[idxFrom].y;
                        float x2 = graphNodes[idxTo].x;
                        float y2 = graphNodes[idxTo].y;
                     

                        float midx = (x1 + x2) / 2;
                        float midy = (y1 + y2) / 2;
                        float dx = x2 - x1;
                        float dy = y2 - y1;
                        float perpx = -dy;
                        float perpy = dx;

                        float ctrlX = midx + perpx * offset / 100.0f;
                        float ctrlY = midy + perpy * offset / 100.0f;

                        
                        float l_d = 99999, l_t = 0;
                        for (float t = 0; t < 1; t += 0.01f) {
                            float cx = (1 - t) * (1 - t) * x1 + 2 * (1 - t) * t * ctrlX + t * t * x2;
                            float cy = (1 - t) * (1 - t) * y1 + 2 * (1 - t) * t * ctrlY + t * t * y2;
                            float dist = sqrt((cx - mouse_x_e)* (cx - mouse_x_e) + (cy - mouse_y_e)* (cy - mouse_y_e));
                            if (dist < l_d) {
                                l_d = dist;
                                l_t = t;
                            }
                        }

                        graphEdges[selectededge].rombX = mouse_x_e;
                        graphEdges[selectededge].rombY = mouse_y_e;
                        graphEdges[selectededge].t = l_t;
                    }
                }
                if (draggingArc && selectedArcDrag != -1) {
                    float mouse_x_e = static_cast<float>(event.mouseMove.x);
                    float mouse_y_e = static_cast<float>(event.mouseMove.y);

                    if (mouse_x_e <= 1350) {

                        int from = graphArcs[selectedArcDrag].ArcFrom;
                        int to = graphArcs[selectedArcDrag].ArcTo;
                        float offset = graphArcs[selectedArcDrag].Offset;

                        int idxFrom = findNodeIndex(from); int idxTo = findNodeIndex(to);
                        float x1 = graphNodes[idxFrom].x;
                        float y1 = graphNodes[idxFrom].y;
                        float x2 = graphNodes[idxTo].x;
                        float y2 = graphNodes[idxTo].y;

                        float midx = (x1 + x2) / 2;
                        float midy = (y1 + y2) / 2;
                        float dx = x2 - x1;
                        float dy = y2 - y1;
                        float perpx = -dy;
                        float perpy = dx;

                        float ctrlX = midx + perpx * offset / 100.0f;
                        float ctrlY = midy + perpy * offset / 100.0f;

                        float l_d = 99999, l_t = 0;
                        for (float t = 0; t < 1; t += 0.01f) {
                            float cx = (1 - t) * (1 - t) * x1 + 2 * (1 - t) * t * ctrlX + t * t * x2;
                            float cy = (1 - t) * (1 - t) * y1 + 2 * (1 - t) * t * ctrlY + t * t * y2;
                            float dist = sqrt((cx - mouse_x_e) * (cx - mouse_x_e) + (cy - mouse_y_e) * (cy - mouse_y_e));
                            if (dist < l_d) {
                                l_d = dist;
                                l_t = t;
                            }
                        }
                        graphArcs[selectedArcDrag].rx = mouse_x_e;
                        graphArcs[selectedArcDrag].ry = mouse_y_e;
                    }
                }

                if (draggingNode && selectedNodeDrag != -1) {
                    float mousex = static_cast<float>(event.mouseMove.x);
                    float mousey = static_cast<float>(event.mouseMove.y);
                    if (mousex <= 1350) {
                        graphNodes[selectedNodeDrag].x += mousex - lastNodex;
                        graphNodes[selectedNodeDrag].y += mousey - lastNodey;
                        lastNodex = mousex;
                        lastNodey = mousey;

                    }
                    int movedNodeId = graphNodes[selectedNodeDrag].id;
                    for (int i = 0; i < loops.size(); i++) {
                        if (loops[i].idLoop == movedNodeId) {
                            float radius = loops[i].radios;
                            float cx = graphNodes[selectedNodeDrag].x;
                            float cy = graphNodes[selectedNodeDrag].y - radius;

                            // Пересчитываем позицию ромбика (например, справа от центра)
                            loops[i].rx = cx + radius;
                            loops[i].ry = cy - 5;
                        }
                    }
                }

                if (draggingLoop && selectedLoopDrag != -1) {
                    if (draggingLoop && selectedLoopDrag != -1 && selectedLoopDrag < loops.size()) {
                        float mousex = static_cast<float>(event.mouseMove.x);
                        float mousey = static_cast<float>(event.mouseMove.y);
                        if (mousex <= 1350) {
                            int id = loops[selectedLoopDrag].idLoop;
                            int index = findNodeIndex(id);
                            float cx = graphNodes[index].x;
                            float cy = graphNodes[index].y - loops[selectedLoopDrag].radios;
                            float dx = mousex - cx;
                            float dy = mousey - cy;

                            float r = sqrt((mousex - cx) * (mousex - cx) + (mousey - cy) * (mousey - cy));
                            r = min(r, 100.0f);

                            loops[selectedLoopDrag].radios = r;
                            loops[selectedLoopDrag].rx = cx + r * cos(loops[selectedLoopDrag].anl);
                            loops[selectedLoopDrag].ry = cy + r * sin(loops[selectedLoopDrag].anl);
                        }
                    }
                    else {
                        draggingLoop = false;
                        selectedLoopDrag = -1;
                    }                    
                }

                if (draggingMatrix) {
                        int mousex = event.mouseMove.x;
                        int mousey = event.mouseMove.y;

                        matX += mousex - lastX;
                        matY += mousey - lastY;

                        lastX = static_cast<float>(mousex); lastY = static_cast<float>(mousey);

                        Rec.setPosition(matX, matY);
                }

                if (draggingMatrixI) {
                       int mousex = event.mouseMove.x;
                       int mousey = event.mouseMove.y;

                       matXin += mousex - lastXin;
                       matYin += mousey - lastYin;

                       lastXin = static_cast<float>(mousex); lastYin = static_cast<float>(mousey);

                       RecIn.setPosition(matXin, matYin);
                }

                if (draggingMatrixW) {
                    int mousex = event.mouseMove.x;
                    int mousey = event.mouseMove.y;

                    matXW += mousex - lastXW;
                    matYW += mousey - lastYW;

                    lastXW = static_cast<float>(mousex); lastYW = static_cast<float>(mousey);

                    RecW.setPosition(matXW, matYW);
                }

                if (draggingMatrixD) {
                    int mousex = event.mouseMove.x;
                    int mousey = event.mouseMove.y;

                    matXD += mousex - lastXD;
                    matYD += mousey - lastYD;

                    lastXD = static_cast<float>(mousex); lastYD = static_cast<float>(mousey);

                    RecD.setPosition(matXW, matYW);
                }
                
                int mosx = event.mouseMove.x; int mosy = event.mouseMove.y;
                if (mosx >= matXin -10 && mosx <= matXin - 20 + wmi && mosy >= matYin - 40 && mosy <= matYin - 40 + 30) {
                    NewColorSoxranit = true;
                    
                }
                else NewColorSoxranit = false;

                if (mosx >= matX - 10 && mosx <= matX - 20 + wm && mosy >= matY - 40 && mosy <= matY - 10) {
                    NewColorSoxranitA = true;
                }
                else NewColorSoxranitA = false;

                if (mosx >= matXW - 10 && mosx <= matXW + wmW - 20 && mosy >= matYW - 40 && mosy <= matYW - 40 + 30) {
                    NewColorSoxranitW = true;
                }
                else NewColorSoxranitW = false;

                if (mosx >= posXMin && mosx <= posXMin + WMin && mosy >= posYMin && mosy <= posYMin + HMin) {
                    NewColorSoxranitMW = true;
                }
                else NewColorSoxranitMW = false;

                if (mosx >= posXMax && mosx <= posXMax + WMax && mosy >= posYMax && mosy <= posYMax + HMax) {
                    NewColorSoxranitWMax = true;
                }
                else NewColorSoxranitWMax = false;
               
                if(mosx >= posXSum && mosx <= posXSum + WSum && mosy >= posYSum && mosy <= posYSum + HSum) {
                    NewColorSoxranitWS = true;
                }
                else NewColorSoxranitWS = false;
            }

            if (event.type == Event::MouseButtonReleased) {
                if (event.mouseButton.button == Mouse::Right) {
                    dragging = false;  // ВЫКЛЮЧАЕМ движение
                    draggingArc = false;
                    draggingMatrix = false;
                    draggingMatrixI = false;
                    draggingNode = false;
                    draggingMatrixW = false;
                    draggingLoop = false;
                    draggingMatrixD = false;
                }
            }
        }

        window.clear(Color(245, 255, 250));

        window.draw(lines);
        window.draw(lines_gor);
        drawNodes(window);
        drawEdges(window);
        drawLoop(window);
        drawArc(window);
        printMenu(window);
        
        if (SHOWADDNODE) window.draw(cellAN);
        if (SHOWDELLNODE) window.draw(cellDN);
        if (SHOWADDEDGE) window.draw(cellAE);
        if (SHOWDELLEDGE) window.draw(cellDE);
        if (SHOWADDLOOP) window.draw(cellAL);
        if (SHOWDELLLOOP) window.draw(cellDL);
        if (SHOWADDARC) window.draw(cellAA);
        if (SHOWDELLARC) window.draw(cellDA);

        if (CM) window.draw(cellM);
        if (MA) {
            PrintAjMatrix(window);
        }
        
        if (MI) { window.draw(cellMI);  PrintInMatrix(window); }
        if (MW) {
            window.draw(cellMW);
            PrintMatrixWeight(window);
        }
        if (DegN) { DegreeNodeMatrix(window); window.draw(cellDegree);}

        if (DELGR) window.draw(cellDG);
        if (WeightEdge) ris(window);
        if (WeightArc) risArc(window);
        if (WeightLoop && DL == false) risLoop(window);
        //window.draw(C);
        window.display();
    }

    return 0;
}