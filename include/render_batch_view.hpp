#pragma once

#include <zerox_render_entity.h>

#include "spans.hpp"

namespace renderer
{
	template<bool IsConst = false>
	struct RenderBatchView2D
	{
		DynamicSpan<RenderEntity2D, IsConst> entities;
	};

	using MutableBatchView2D	= RenderBatchView2D<>;
	using ConstBatchView2D		= RenderBatchView2D<true>;

	inline constexpr ConstBatchView2D toConst(const MutableBatchView2D& view)
	{
		return {
			.entities = view.entities
		};
	}
}
