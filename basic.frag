#version 330 core

in vec4 channelCol;
in vec2 channelTex;
in vec3 FragPos;
in vec3 Normal;

uniform vec3 lightPos;
uniform vec3 lightColor;
uniform float lightIntensity;

out vec4 outCol;

uniform sampler2D uTex;
uniform bool useTex;
uniform bool transparent;
uniform vec4 uColor; //DODALA
uniform vec3 viewPos;


void main()
{
    vec4 baseColor;

    if (!useTex)
        baseColor = uColor;
    else
        baseColor = texture(uTex, channelTex);

    // --- SVETLO ---
    vec3 norm = normalize(Normal);
    vec3 lightDir = normalize(lightPos - FragPos);

    float diff = max(dot(norm, lightDir), 0.0);
    vec3 diffuse = diff * lightColor * lightIntensity;

    vec3 viewDir = normalize(viewPos - FragPos);
    vec3 reflectDir = reflect(-lightDir, norm);

    float spec = pow(max(dot(viewDir, reflectDir), 0.0), 32);
    vec3 specular = spec * lightColor * 0.6;


    vec3 ambient = 0.5 * lightColor;

    vec3 finalColor = (ambient + diffuse + specular) * baseColor.rgb;

    outCol = vec4(finalColor, baseColor.a);
}
