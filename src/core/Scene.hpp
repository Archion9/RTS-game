#ifndef SCENE_HPP
#define SCENE_HPP

class Scene
{
public:
	Scene() = default;
	virtual ~Scene() = default;

	virtual void OnEnter(){ };
	virtual void OnExit(){ };

	virtual void Update(float deltatime) = 0;
	virtual void Draw() = 0;
	
};


#endif // SCENE_H