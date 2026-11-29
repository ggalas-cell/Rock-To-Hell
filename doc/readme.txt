update (cpu)

time 
input
engine,physics, gameplay
purge

Render(gpu)
Update buffer
Draw


Class app (Boite englobante) , App::Get() ou GetApp() ou ya tout dedans

privilégier if(condition==false) au lieu de if(!condition)
Pensez a écrire tous vos floats 0.0f
préférer multiplication au division  *0.5f et non /2.0f
float ratioInv =  1/ratio; float result = x * ratioInv;
privilegiez fonction courtes réutilisable

Préfixez vos variables membres et vos pointeurs (ex : m_a , pA , m_pa)

privilégiez les fonctions courtes

utilisez les ASSERT et BREAKPOINT


Vertex----------------------------------

Vertex -> position vertices = point  en rendu temps réel une face est un triangle 
vertex -> Couleur 
float3 position // xyz
float4 color // rgba (entre 0 et 1)
float2 uv // xy coords texture
flaot3 normal //xyz
float3 tangent // xyz
flaot3 binormal//xyz 


Vertex : position  position reste fixe 

local space
world space
view space     			view est l'inverse de la caméra
screen space


vertex : normal , tangent 

vecteur normalisez xyz normaliser = distance = 1

Red
Green		entre 0 et 1     il existe plusieurs représentations d'une couleur RGB , HSL, HSV, YUV.. (hue,sat,lum) (couleur, saturation,lumiere)
Blue 
Aplha

Vertex : uv 

U : coordonnée X de la texture
V : coordonnée Y de la texture valeurs comprises entre 0 et 1

plusieurs vertice 3 exemple = triangle 
plusieurs triangle = mèche

triangle list
triangle strip -> garder 1 point pour plusieurs lumière
  
ordre des points est important pour définir le coté visible du triangle DX12 (par défaut affiche face avant (CULL_BACK)
Face avant (anti horaire)

Clock Winding order (1-> 3 ->2)
Counter Clowise Winding Order (1 -> 2 -> 3)


Mesh contient

Tableau vertices (struct : pos, uv, color…)
tableau d'inces (3 par triangle en LIST : des int16)
si les vertices sont partagés par plusieurs triangles ou 

tableau de vertices (3 par triangle ) 
chaque triangles possède ses propres vertices

LOD Level of detail 

SHADER----------------------------

SHADER = chaque pixel a afficher sur l'écran

Vertex Shader

UN appel par vertex de la géométrie a dessiner

Input C++/C# (CPU)			output
vbuf, matrix, states…     		struct pixel shader appeler par pixel

Pixel Shader un appel par pixel à dessiner sur la render target (RT)

input
la sortie du Vertex Shader avec des valeurs interpolées 

output la couleur du pixel au format RGBA

possible de stocker n'importe quel type de valeur dans les struct du shader, y compris dans 


UNITY référence 
méthode 1 :  fragment shader 

	Vertex shader -> vertex shader
	Fragment shader -> Pixel Shader
Méthode 2 :  Surface shader 
Meme principe avec une gestion interne de l'éclairage/ombre… 

void surf (Input IN, inout Surface0utput o)
{
	o.Albeedo = tex2
}


TRANSFORM
Matrice de transformation   

axe de transformation x,y,z
Axe de transformation local: Yaw(x) pitch(y) roll(z) 

Gimbal Lock

solution ? quaternion vector4
xyzw


struct TRANSFORM
{
	VECTOR3 vSca;  // scaling échelle 

	VECTOR3 vDir;  // direction x
	VECTOR3 vRight; // y
	VECTOR3 vUp; // z
	QUATERNION qRot;
	MATRIX mRot;

	VECTOR3 vPos;
	MATRIX matrix;
	
}



void Identity();
void FromMatrix(MATRIX* pMat);
void UpdateRotationFromVectors();
void UpdateRotationFromQuaternion();
void UpdateRotationFromMatrix();
void UpdateMatrix();
void Rotate(float yaw, float pitch , float roll);
void Rotate (float yaw , float pitch , float roll);
void RotateYaw(float angle);


WVP MATIX (World View Projection)

World Matrix matrice de votre modèle 
View Matrix la matrice finale de votre caméra
Projection matrix
3D vers 2D 
WVP MATRIX pour les shader

UNITY

