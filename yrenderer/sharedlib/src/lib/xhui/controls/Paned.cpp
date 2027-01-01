//
// Created by michi on 2027-01-01.
//

#include "Paned.h"
#include "../Painter.h"
#include "../Theme.h"
#include <lib/base/iter.h>

namespace xhui {

Paned::Paned(const string& id): Control(id) {
	size_mode_x = SizeMode::Expand;//ForwardChild;
	size_mode_y = SizeMode::Expand;
	spacing = 10;
	orientation = Orientation::HORIZONTAL;
}

void Paned::on_mouse_move(const vec2& m, const vec2& d) {
	if (get_window()->button(0)) {
		if (handle_hover >= 0)
			// drag handle
			try_update_handle_pos(handle_hover, m);
	} else {
		handle_hover = get_handle_hover(m);
		if (handle_hover >= 0)
			get_window()->set_cursor((orientation == Orientation::HORIZONTAL) ? CursorType::ResizeHorizontal : CursorType::ResizeVertical);
		else
			get_window()->set_cursor(CursorType::PointingHand);
		request_redraw();
	}
}

void Paned::try_update_handle_pos(int index, const vec2& m) {
	const float pos = (orientation == Orientation::HORIZONTAL) ? m.x : m.y;

	float total_min_size = 0;
	for (auto& c: children)
		total_min_size += c.min_size;

	const float total_size = (orientation == Orientation::HORIZONTAL) ? area.width() : area.height();
	const float total_free = total_size - total_min_size - spacing * (float)(children.num - 1);

	Array<float> wanted_size;
	for (const auto& c: children)
		wanted_size.add(c.size);
	wanted_size[index-1] = pos - children[index-1].offset;
	wanted_size[index] = children[index].offset + children[index].size - pos;

	for (const auto& [i, c]: enumerate(children)) {
		c.weight = clamp((wanted_size[i] - children[i].min_size) / total_free, 0.0f, 1.0f);
		if (c.child) {
			if (orientation == Orientation::HORIZONTAL)
				c.child->greed_factor.x = c.weight;
			else
				c.child->greed_factor.y = c.weight;
		}
	}

	request_update_layout();

}

int Paned::get_handle_hover(const vec2& m) const {
	if (orientation == Orientation::HORIZONTAL) {
		for (int i=1; i<children.num; i++)
			if (m.x >= children[i].offset - spacing and m.x < children[i].offset)
				return i;
	} else {
		for (int i=1; i<children.num; i++)
			if (m.y >= children[i].offset - spacing and m.y < children[i].offset)
				return i;
	}
	return -1;
}

void Paned::on_mouse_leave(const vec2& m) {
	handle_hover = -1;
	request_redraw();
}

void Paned::_draw(Painter* p) {
	for (auto& c: children)
		if (c.child and c.child->visible)
			c.child->_draw(p);

	// handles
	if (orientation == Orientation::HORIZONTAL) {
		const float dy = min(area.height() / 2, 40.0f);
		for (int i=1; i<children.num; i++) {
			auto& c = children[i];
			p->set_color(Theme::_default.background_button);
			if (handle_hover == i)
				p->set_color(Theme::_default.background_hover);
			p->set_line_width(1);
			p->draw_line({c.offset - spacing/2 - 2, area.center().y - dy}, {c.offset - spacing/2 - 2, area.center().y + dy});
			p->draw_line({c.offset - spacing/2 + 2, area.center().y - dy}, {c.offset - spacing/2 + 2, area.center().y + dy});
		}
	} else {
		const float dx = min(area.width() / 2, 40.0f);
		for (int i=1; i<children.num; i++) {
			auto& c = children[i];
			p->set_color(Theme::_default.background_button);
			if (handle_hover == i)
				p->set_color(Theme::_default.background_hover);
			p->set_line_width(1);
			p->draw_line({area.center().x - dx, c.offset - spacing/2 - 2}, {area.center().x + dx, c.offset - spacing/2 - 2});
			p->draw_line({area.center().x - dx, c.offset - spacing/2 + 2}, {area.center().x + dx, c.offset - spacing/2 + 2});
		}
	}
}

void Paned::add_child(shared<Control> c, int x, int y) {
	if (x >= children.num)
		children.resize(x + 1);
	if (children[x].child)
		remove_child(children[x].child.get());

	children[x].child = c;
	if (owner)
		c->_register(owner);
}

void Paned::remove_child(Control* c) {
	c->_unregister();
	for (auto& cc: children)
		if (cc.child == c)
			cc.child = nullptr;
}

Array<const layout::Node*> Paned::_get_children(ChildFilter f) const {
	Array<const Node*> r;
	for (const auto& c: children)
		if (c.child and (c.child->visible or f == ChildFilter::All))
			r.add(c.child.get());
	return r;
}

void Paned::negotiate_content_area(const rect& available) {
	// min sizes
	for (auto& c: children) {
		c.min_size = 0;
		if (c.child and c.child->visible) {
			if (orientation == Orientation::HORIZONTAL) {
				c.min_size = c.child->effective_min_size().x;
				c.weight = c.child->greed_factor.x;
			} else {
				c.min_size = c.child->effective_min_size().y;
				c.weight = c.child->greed_factor.y;
			}
		}
	}

	float total_weight = 0;
	float total_min_size = 0;
	for (auto& c: children) {
		total_weight += c.weight;
		total_min_size += c.min_size;
	}

	float offset = (orientation == Orientation::HORIZONTAL) ? available.x1 : available.y1;
	float total_size = (orientation == Orientation::HORIZONTAL) ? available.width() : available.height();
	for (auto& c: children) {
		c.offset = offset;
		c.size = (total_size - total_min_size) * c.weight / total_weight + c.min_size;
		if (c.child) {
			if (orientation == Orientation::HORIZONTAL)
				c.child->negotiate_outer_area({offset, offset + c.size, available.y1, available.y2});
			else
				c.child->negotiate_outer_area({available.x1, available.x2, offset, offset + c.size});
		}
		offset += c.size + spacing;
	}
}

vec2 Paned::get_content_min_size() const {
	vec2 s = {0,0};

	// children
	for (auto& c: children)
		if (c.child) {
			const auto ss = c.child->effective_min_size();
			if (orientation == Orientation::HORIZONTAL) {
				s.x += ss.x;
				s.y = max(s.y, ss.y);
			} else {
				s.x = max(s.x, ss.x);
				s.y += ss.y;
			}
		}

	// handles
	if (orientation == Orientation::HORIZONTAL)
		s.x += (float)(children.num - 1) * spacing;
	else
		s.y += (float)(children.num - 1) * spacing;
	return s;
}

void Paned::set_option(const string &key, const string &value) {
	if (key == "count") {
		children.resize(value._int());
		request_update_layout();
	} else if (key == "horizontal") {
		orientation = Orientation::HORIZONTAL;
		request_update_layout();
	} else if (key == "vertical") {
		orientation = Orientation::VERTICAL;
		request_update_layout();
	} else {
		Control::set_option(key, value);
	}
}
} // xhui