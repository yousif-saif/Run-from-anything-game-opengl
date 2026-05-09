#include "../header/Block.h"


using namespace std;


pair<vector<Vertex>, vector<GLuint>> generateBlock(glm::vec3 center, float w, float h, float l) {
    struct Face {
        glm::vec3 normal;
        glm::vec3 v[4];
    };

    Face faces[6] = {
        // Front (+Z)
        {{ 0,  0,  1}, {
            {-w, -h,  l},
            { w, -h,  l},
            { w,  h,  l},
            {-w,  h,  l}
        }},
        // Back (-Z)
        {{ 0,  0, -1}, {
            { w, -h, -l},
            {-w, -h, -l},
            {-w,  h, -l},
            { w,  h, -l}
        }},
        // Left (-X)
        {{-1,  0,  0}, {
            {-w, -h, -l},
            {-w, -h,  l},
            {-w,  h,  l},
            {-w,  h, -l}
        }},
        // Right (+X)
        {{ 1,  0,  0}, {
            { w, -h,  l},
            { w, -h, -l},
            { w,  h, -l},
            { w,  h,  l}
        }},
        // Bottom (-Y)
        {{ 0, -1,  0}, {
            {-w, -h, -l},
            { w, -h, -l},
            { w, -h,  l},
            {-w, -h,  l}
        }},
        // Top (+Y)
        {{ 0,  1,  0}, {
            {-w,  h,  l},
            { w,  h,  l},
            { w,  h, -l},
            {-w,  h, -l}
        }},
    };

    glm::vec2 UVs[4] = {{0,0}, {1,0}, {1,1}, {0,1}};

    vector<Vertex> vertices;
    vector<GLuint> indices;

    for (int i = 0; i < 6; i++) {
        GLuint start = vertices.size();

        for (int v = 0; v < 4; v++) {
            vertices.push_back({
                faces[i].v[v],
                faces[i].normal,
                glm::vec3(1.0f),
                UVs[v]
            });
        }

        indices.insert(indices.end(), {
            start, start+1, start+2,
            start+2, start+3, start
        });
    }

    return {vertices, indices};
}



pair<vector<Vertex>, vector<GLuint>> genrateSurface(glm::vec3 center, float w, float l) {     
    float x = center.x;
    float y = center.y;
    float z = center.z;

    vector<Vertex> vertices = 
    { //         COORDINATES        /                NORMALS                /       COLORS       /         TexCoord     
        Vertex{glm::vec3(-w, y, -l),		     glm::vec3(0.0f, 1.0f, 0.0f),       glm::vec3(0.0f),    glm::vec2(0.0f, 0.0f)}, // bottom left
        Vertex{glm::vec3( w, y, -l),		     glm::vec3(0.0f, 1.0f, 0.0f),       glm::vec3(0.0f),    glm::vec2(0.0f, 1.0f)}, // top left
        Vertex{glm::vec3( w, y,  l),		     glm::vec3(0.0f, 1.0f, 0.0f),       glm::vec3(0.0f),    glm::vec2(1.0f, 1.0f)}, // top right
        Vertex{glm::vec3(-w, y,  l),		     glm::vec3(0.0f, 1.0f, 0.0f),       glm::vec3(0.0f),    glm::vec2(1.0f, 0.0f)} //  bottom right
    };

    vector<GLuint> indices = {
        0, 1, 2,
        0, 2, 3
    };

    return make_pair(vertices, indices);

}




Block::Block(Texture texture, float angle, float w, float l, float h, glm::vec3 scale, glm::vec3 center, glm::vec3 axis) {
    Block::angle = angle;
    Block::scale = scale;
    Block::center = center;
    Block::axis = axis;
    Block::width = w;
    Block::length = l;
    Block::height = h;
    
    w *= 0.5;
    h *= 0.5;
    l *= 0.5;

    glm::mat4 matrix = glm::mat4(1.0f);
    matrix = glm::translate(matrix, center);
    matrix = glm::rotate(matrix, glm::radians(angle), axis);
    matrix = glm::scale(matrix, scale);
    Block::blockMatrix = matrix;

    pair<vector<Vertex>, vector<GLuint>> obj;

    if (h == 0) { 
        obj = genrateSurface(center, w, l);
    }
    else {
        obj = generateBlock(center, w, h, l);
    }

    vector<Vertex> vertices = obj.first;
    vector<GLuint> indices = obj.second;

    vector<Texture> textures;
    textures.push_back(texture);
    Mesh mesh(vertices, indices, textures);

    Block::blockMesh = mesh;

}


glm::vec3 getCollisionNormal(glm::vec3 point, float minX, float maxX, float minZ, float maxZ) {
    float toMinXDist = glm::distance(point.x, minX);
    float toMaxXDist = glm::distance(point.x, maxX);
    float dx = min(toMinXDist, toMaxXDist);

    float toMinZDist = glm::distance(point.z, minZ);
    float toMaxZDist = glm::distance(point.z, maxZ);
    float dz = min(toMinZDist, toMaxZDist);

    if (dx < dz) {
        if (toMinXDist < toMaxXDist) {
            return glm::vec3(-1.0f, 0.0f, 0.0f);
        } else {
            return glm::vec3(1.0f, 0.0f, 0.0f);

        }

    } else {
        if (toMinZDist < toMaxZDist) {
            return glm::vec3(0.0f, 0.0f, -1.0f);
        } else {
            return glm::vec3(0.0f, 0.0f, 1.0f);

        }
    }

}

bool Block::collision(glm::vec3 point, glm::vec3& normal) {
    glm::mat4 inv = glm::inverse(blockMatrix);
    glm::vec4 localPoint = inv * glm::vec4(point, 1.0f);

    float padding = 0.1f;

    float minX = (-width / 2.0f)-padding;
    float maxX =  (width / 2.0f)+padding;

    float minZ = (-length / 2.0f)-padding;
    float maxZ =  (length / 2.0f)+padding;


    // normal = getCollisionNormal(point, minX, maxX, minZ, maxZ); 

    if ((localPoint.x >= minX && localPoint.x <= maxX) &&
        (localPoint.z >= minZ && localPoint.z <= maxZ)) {
        
        glm::vec3 localNormal = getCollisionNormal(glm::vec3(localPoint), minX, maxX, minZ, maxZ);
        glm::mat3 normalMatrix = glm::transpose(glm::inverse(glm::mat3(blockMatrix)));
        normal = glm::normalize(normalMatrix * localNormal);
        // cout << "COLLIDED" << endl;
        // cout << "X NORMAL: " << normal.x << "Z NORMAL: " << normal.z << endl;
        return true; 
    } else {
        // cout << "NO COLISION" << endl;
    }

    return false;
}

void Block::Draw(Shader &shader, Player &player, glm::mat4 model) {
    if (model == glm::mat4(1.0f)) {
        blockMesh.Draw(shader, player, Block::blockMatrix);

    } else {
        blockMesh.Draw(shader, player, model);


    }
}
