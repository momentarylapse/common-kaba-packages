//
// Created by michi on 2027-01-01.
//

#pragma once

#include "Control.h"

namespace xhui {

	class Paned : public Control {
	public:
		Paned(const string& id);
		void negotiate_content_area(const rect& available) override;
		vec2 get_content_min_size() const override;
		void _draw(Painter* p) override;

		void on_mouse_move(const vec2& m, const vec2& d) override;
		void on_mouse_leave(const vec2& m) override;

		void set_option(const string &key, const string &value) override;

		int get_handle_hover(const vec2& m) const;
		void try_update_handle_pos(int index, const vec2& m);

		float spacing;
		int handle_hover = -1;
		Orientation orientation;
		struct Child {
			shared<Control> child;
			float weight = 1;
			float min_size = -1;
			float size = -1;
			float offset = 0;
		};
		Array<Child> children;
		Array<const Node*> _get_children(ChildFilter f) const override;
		void add_child(shared<Control> c, int x, int y) override;
		void remove_child(Control* c) override;
	};

} // xhui
