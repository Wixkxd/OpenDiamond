#version 430

layout(location = 0) in vec3 inPosition;  // 頂点座標
layout(location = 1) in vec2 inTexCoord;  // UV座標

out vec2 TexCoords;  // フラグメントシェーダーへ渡すUV

uniform mat4 modelViewProjMatrix;  // MVP行列

void main() {
    gl_Position = modelViewProjMatrix * vec4(inPosition, 1.0); // 画面座標へ変換
    TexCoords = inTexCoord;  // UV座標をそのまま渡す
}
