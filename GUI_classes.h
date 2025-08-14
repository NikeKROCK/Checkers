#pragma once
#include <SFML/Graphics.hpp>

using namespace sf;
Font UsingFont;
void noFunction(std::vector<char*>& data) {}
class TextWindow {
private:
	RectangleShape shap;
	std::vector<Text> text;
	Color Background_Color;
	Color Text_Color;
	int CharPointer = 0;
public:
	TextWindow(int x = 0, int y = 0, int w = 100, int h = 100, Color Background_Color = Color(5, 8, 17, 0), Color Text_Color = Color(100, 100, 170, 0)) :Background_Color{ Background_Color }, Text_Color{Text_Color} {
		shap.setFillColor(Background_Color);
		shap.setPosition(x, y);
		shap.setSize(Vector2f(w, h));
	}

};

class slider {
		
};

class Button {
	public:
		bool isButtonBlocked = false;
	private:
	    bool isVisible{ true };
	    RectangleShape shap;
	    Text txt;
	    Color nColor;
	    Color fColor;
	    int returnCode;
		std::vector<char*> data;
		void (*fn)(std::vector<char*>& data);
	public:
		
		//constructors||destructor
		Button(int x = 0, int y = 0, int w = 100, int h = 100, int code = 0, void (*fn)(std::vector<char*>& data) = nullptr, std::vector<char*> data = {}, Color sColor = Color(100, 100, 100), Color lColor = Color(10, 10, 10)) 
			:data{ data }, nColor{ sColor }, fColor{ lColor }, returnCode{ code }, fn{ fn }{
	        txt.setCharacterSize(16);
			txt.setString("exit");
	        txt.setPosition(x, y);
			txt.setFont(UsingFont);
	        txt.setFillColor(Color::White);
			/*Text text;
		    text.setFont(font);
			text.setCharacterSize(24); // in pixels, not points!
			text.setFillColor(sf::Color::Red);
			text.setStyle(sf::Text::Bold | sf::Text::Underlined);
			text.setPosition(10, 20);*/
	        shap.setFillColor(nColor);
	        shap.setOutlineColor(Color(nColor.r - 30, nColor.g - 30, nColor.b - 30));
	        shap.setOutlineThickness(2);
	        shap.setPosition(x, y);
	        shap.setSize(Vector2f(w, h));
			
	    }
		public:
		void SetData(std::vector<char*> dataNew) {
			data = dataNew;
		}
		void SetFunction(void (*fnNew)(std::vector<char*>& data)) {
			fn = fnNew;
		}
		void Func(std::vector<char*> dataNew) {
			if(!isButtonBlocked)fn(dataNew);
		}
		void Func() {
			if (!isButtonBlocked && fn)fn(data);
		}
	    void active(bool md) {
	        if (md && !isButtonBlocked) {
	            shap.setFillColor(fColor);
	            shap.setOutlineColor(Color(fColor.r - 30, fColor.g - 30, fColor.b - 30));
	        }
	        else {
	            shap.setFillColor(nColor);
	            shap.setOutlineColor(Color(nColor.r - 30, nColor.g - 30, nColor.b - 30));
	        }
	    }
	    bool IsIn(RenderWindow& rw) {
	
	        return shap.getGlobalBounds().contains(Mouse::getPosition(rw).x, Mouse::getPosition(rw).y);
	    }
	    int Click(RenderWindow& rw) {
			if (IsIn(rw)) {
				return returnCode;
			}
	        return -1;
	    }
		int getCode() {
			return returnCode;
		}
	    void Invis() {
	        isVisible = false;
	    }
	    RectangleShape& getShape() {
	        return shap;
	    }
	    Text& getText() {
	        return txt;
	    }
	    void ChangeCode(int c) {
	        returnCode = c;
	    }
	
	};
template<typename T>
void GUIdraw(RenderWindow& rw,T& obj) {
	if constexpr (std::is_member_function_pointer_v<decltype(&T::getShape)>) {
		rw.draw(obj.getShape());
	}
	if constexpr (std::is_member_function_pointer_v<decltype(&T::getText)>) {
		rw.draw(obj.getText());
	}
}
class TextButton:Text {
public:
	bool isButtonBlocked = false;
private:
	bool isVisible{ true };
	Color nColor;
	RectangleShape shap;
	Color fColor;
	int returnCode;
	std::vector<char*> data;
	void (*fn)(std::vector<char*>& data);
public:

	//constructors||destructor
	TextButton(int x = 0, int y = 0, int w = 100, int h = 100, 
		int code = 0, void (*fn)(std::vector<char*>& data) = nullptr,std::vector<char*> data = {}, 
		Color sColor = Color(100, 100, 100), Color lColor = Color(10, 10, 10))
		:data{ data }, nColor{ sColor }, fColor{ lColor }, returnCode{ code }, fn{ fn }{
		setCharacterSize(16);
		setString("exit");
		setPosition(x, y);
		setFont(UsingFont);
		setFillColor(Color::White);
		shap.setFillColor(nColor);
		shap.setOutlineColor(Color(nColor.r - 30, nColor.g - 30, nColor.b - 30));
		shap.setOutlineThickness(2);
		shap.setPosition(x, y);
		shap.setSize(Vector2f(w, h));
	}
public:
	void SetData(std::vector<char*> dataNew) {
		data = dataNew;
	}
	void SetFunction(void (*fnNew)(std::vector<char*>& data)) {
		fn = fnNew;
	}
	void Func(std::vector<char*> dataNew) {
		if (!isButtonBlocked)fn(dataNew);
	}
	void Func() {
		if (!isButtonBlocked && fn)fn(data);
	}
	void active(bool md) {
		if (md && !isButtonBlocked) {
			shap.setFillColor(fColor);
			shap.setOutlineColor(Color(fColor.r - 30, fColor.g - 30, fColor.b - 30));
		}
		else {
			shap.setFillColor(nColor);
			shap.setOutlineColor(Color(nColor.r - 30, nColor.g - 30, nColor.b - 30));
		}
	}
	bool IsIn(RenderWindow& rw) {

		return shap.getGlobalBounds().contains(Mouse::getPosition(rw).x, Mouse::getPosition(rw).y);
	}
	int Click(RenderWindow& rw) {
		if (IsIn(rw)) {
			return returnCode;
		}
		return -1;
	}
	int getCode() {
		return returnCode;
	}
	void Invis() {
		isVisible = false;
	}
	RectangleShape& getShape() {
		return shap;
	}
	void ChangeCode(int c) {
		returnCode = c;
	}
protected:
	virtual void draw(sf::RenderTarget& target, sf::RenderStates states) const override {
		target.draw(shap, states);
		target.draw(static_cast<const sf::Text&>(*this), states);
	}
};
//template<typename T>
//void GUIdraw(RenderWindow& rw, T& obj) {
//	if constexpr (std::is_member_function_pointer_v<decltype(&T::getShape)>) {
//		rw.draw(obj.getShape());
//	}
//	if constexpr (std::is_member_function_pointer_v<decltype(&T::getText)>) {
//		rw.draw(obj.getText());
//	}
//}
	/*class MainButton {
		RectangleShape shap;
		IntRect sz;
		Text txt;
		int menudx{ sz.width }, menudy{ sz.height };
		Color nColor{ Color(100,100,100) };
		Color fColor{ Color(100,100,200) };
		std::vector<Button> buttons;
	}*/