#include "AqueCore/Renderer/Renderer2D.h"

#include "AqueCore/Log.h"
#include "AqueCore/Renderer/Renderer.h"
#include "AqueCore/Renderer/Shader.h"
#include "AqueCore/Renderer/VertexArray.h"
#include "AqueCore/Utils/UTF8.h"

#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include <memory>
#include <vector>

namespace AQC
{
	struct TextVertex
	{
		glm::vec3 Position{ 0.0f };
		glm::vec2 TexCoord{ 0.0f };
		glm::vec4 Color{ 1.0f };
	};

	static constexpr uint32_t MaxTextQuads = 4096;

	struct Renderer2DData
	{
		Ref<Shader> QuadShader;
		Ref<VertexArray> QuadVertexArray;
		Ref<Texture2D> WhiteTexture;

		Ref<Shader> TextShader;
		Ref<VertexArray> TextVertexArray;
		Ref<VertexBuffer> TextVertexBuffer;
		Ref<Texture2D> TextAtlas;
		std::vector<TextVertex> TextVertices;
		uint32_t TextQuadCount = 0;

		glm::mat4 ViewProjection{ 1.0f };
		Renderer2D::Statistics Stats;
	};

	static std::unique_ptr<Renderer2DData> s_Data;

	void Renderer2D::Init()
	{
		s_Data = std::make_unique<Renderer2DData>();

		const std::string vertexSrc = R"(
			#version 330 core

			layout(location = 0) in vec3 a_Position;
			layout(location = 1) in vec2 a_TexCoord;

			uniform mat4 u_ViewProjection;
			uniform mat4 u_Transform;

			out vec2 v_TexCoord;

			void main()
			{
				v_TexCoord = a_TexCoord;
				gl_Position = u_ViewProjection * u_Transform * vec4(a_Position, 1.0);
			}
		)";

		const std::string fragmentSrc = R"(
			#version 330 core

			in vec2 v_TexCoord;
			out vec4 color;

			uniform sampler2D u_Texture;
			uniform vec4 u_Tint;
			uniform float u_Tiling;
			uniform vec2 u_UVMin;
			uniform vec2 u_UVMax;

			void main()
			{
				vec2 uv = mix(u_UVMin, u_UVMax, v_TexCoord * u_Tiling);
				color = texture(u_Texture, uv) * u_Tint;
			}
		)";

		s_Data->QuadShader = Shader::Create(vertexSrc, fragmentSrc);

		// Unit quad centered on the origin.
		float vertices[] = {
			-0.5f, -0.5f, 0.0f,  0.0f, 0.0f,
			 0.5f, -0.5f, 0.0f,  1.0f, 0.0f,
			 0.5f,  0.5f, 0.0f,  1.0f, 1.0f,
			-0.5f,  0.5f, 0.0f,  0.0f, 1.0f
		};
		uint32_t indices[] = { 0, 1, 2, 2, 3, 0 };

		s_Data->QuadVertexArray = VertexArray::Create();

		Ref<VertexBuffer> vertexBuffer = VertexBuffer::Create(vertices, sizeof(vertices));
		vertexBuffer->SetLayout({
			{ ShaderDataType::Float3, "a_Position" },
			{ ShaderDataType::Float2, "a_TexCoord" }
		});
		s_Data->QuadVertexArray->AddVertexBuffer(vertexBuffer);

		Ref<IndexBuffer> indexBuffer = IndexBuffer::Create(indices, 6);
		s_Data->QuadVertexArray->SetIndexBuffer(indexBuffer);

		s_Data->WhiteTexture = Texture2D::Create(1, 1);
		const uint32_t whitePixel = 0xFFFFFFFF;
		s_Data->WhiteTexture->SetData(&whitePixel, sizeof(whitePixel));

		const std::string textVertexSrc = R"(
			#version 330 core

			layout(location = 0) in vec3 a_Position;
			layout(location = 1) in vec2 a_TexCoord;
			layout(location = 2) in vec4 a_Color;

			uniform mat4 u_ViewProjection;

			out vec2 v_TexCoord;
			out vec4 v_Color;

			void main()
			{
				v_TexCoord = a_TexCoord;
				v_Color = a_Color;
				gl_Position = u_ViewProjection * vec4(a_Position, 1.0);
			}
		)";

		const std::string textFragmentSrc = R"(
			#version 330 core

			in vec2 v_TexCoord;
			in vec4 v_Color;
			out vec4 color;

			uniform sampler2D u_Texture;

			void main()
			{
				color = texture(u_Texture, v_TexCoord) * v_Color;
			}
		)";

		s_Data->TextShader = Shader::Create(textVertexSrc, textFragmentSrc);
		s_Data->TextVertexArray = VertexArray::Create();
		s_Data->TextVertexBuffer = VertexBuffer::Create(
			static_cast<uint32_t>(MaxTextQuads * 4 * sizeof(TextVertex))
		);
		s_Data->TextVertexBuffer->SetLayout({
			{ ShaderDataType::Float3, "a_Position" },
			{ ShaderDataType::Float2, "a_TexCoord" },
			{ ShaderDataType::Float4, "a_Color" }
		});
		s_Data->TextVertexArray->AddVertexBuffer(s_Data->TextVertexBuffer);

		std::vector<uint32_t> textIndices(MaxTextQuads * 6);
		for (uint32_t quad = 0; quad < MaxTextQuads; ++quad)
		{
			const uint32_t base = quad * 4;
			const uint32_t offset = quad * 6;
			textIndices[offset + 0] = base + 0;
			textIndices[offset + 1] = base + 1;
			textIndices[offset + 2] = base + 2;
			textIndices[offset + 3] = base + 2;
			textIndices[offset + 4] = base + 3;
			textIndices[offset + 5] = base + 0;
		}

		Ref<IndexBuffer> textIndexBuffer = IndexBuffer::Create(
			textIndices.data(),
			static_cast<uint32_t>(textIndices.size())
		);
		s_Data->TextVertexArray->SetIndexBuffer(textIndexBuffer);
		s_Data->TextVertices.reserve(MaxTextQuads * 4);
	}

	void Renderer2D::Shutdown()
	{
		s_Data.reset();
	}

	void Renderer2D::BeginScene(const Camera& camera)
	{
		if (!s_Data)
			return;

		s_Data->ViewProjection = camera.GetViewProjectionMatrix();
		s_Data->TextVertices.clear();
		s_Data->TextQuadCount = 0;
		s_Data->TextAtlas.reset();
		ResetStats();
	}

	void Renderer2D::EndScene()
	{
		FlushText();
	}

	void Renderer2D::DrawQuad(const glm::vec2& position, const glm::vec2& size, const glm::vec4& color)
	{
		glm::mat4 transform = glm::translate(glm::mat4(1.0f), glm::vec3(position.x, position.y, 0.0f));
		transform = glm::scale(transform, glm::vec3(size.x, size.y, 1.0f));
		DrawQuadInternal(transform, s_Data ? s_Data->WhiteTexture : nullptr, color, 1.0f, glm::vec2(0.0f), glm::vec2(1.0f));
	}

	void Renderer2D::DrawQuad(
		const glm::vec2& position,
		const glm::vec2& size,
		const Ref<Texture2D>& texture,
		const glm::vec4& tint,
		float tiling
	)
	{
		glm::mat4 transform = glm::translate(glm::mat4(1.0f), glm::vec3(position.x, position.y, 0.0f));
		transform = glm::scale(transform, glm::vec3(size.x, size.y, 1.0f));
		DrawQuadInternal(transform, texture, tint, tiling, glm::vec2(0.0f), glm::vec2(1.0f));
	}

	void Renderer2D::DrawSprite(const Sprite& sprite)
	{
		glm::mat4 transform = glm::translate(glm::mat4(1.0f), glm::vec3(sprite.Position.x, sprite.Position.y, 0.0f));
		transform = glm::scale(transform, glm::vec3(sprite.Size.x, sprite.Size.y, 1.0f));
		DrawQuadInternal(transform, sprite.Texture, sprite.Color, sprite.Tiling, glm::vec2(0.0f), glm::vec2(1.0f));
	}

	void Renderer2D::DrawQuad(const glm::mat4& transform, const glm::vec4& color)
	{
		const Ref<Texture2D>& texture = s_Data ? s_Data->WhiteTexture : nullptr;
		DrawQuadInternal(transform, texture, color, 1.0f, glm::vec2(0.0f), glm::vec2(1.0f));
	}

	void Renderer2D::DrawQuad(
		const glm::mat4& transform,
		const Ref<Texture2D>& texture,
		const glm::vec4& tint,
		float tiling
	)
	{
		DrawQuadInternal(transform, texture, tint, tiling, glm::vec2(0.0f), glm::vec2(1.0f));
	}

	void Renderer2D::DrawString(
		const Ref<Font>& font,
		const std::string& text,
		const glm::vec2& position,
		const glm::vec4& color,
		float scale
	)
	{
		if (!font || text.empty())
			return;

		const TextLayout layout(font, text, 0.0f, scale);
		DrawTextLayout(layout, position, color);
	}

	void Renderer2D::DrawTextLayout(
		const TextLayout& layout,
		const glm::vec2& position,
		const glm::vec4& color
	)
	{
		if (!s_Data || layout.IsEmpty())
			return;

		const Ref<Font>& font = layout.GetFont();
		if (!font)
			return;

		const Ref<Texture2D>& atlas = font->GetAtlas();
		if (!atlas)
			return;

		const float scale = layout.GetScale();
		const std::vector<TextGlyph>& glyphs = layout.GetGlyphs();

		for (const TextGlyph& textGlyph : glyphs)
		{
			const Glyph& glyph = textGlyph.GlyphData;

			if (!glyph.Valid || glyph.Size.x <= 0.0f || glyph.Size.y <= 0.0f)
				continue;

			const glm::vec2 size = glyph.Size * scale;
			const glm::vec2 worldTopLeft(
				position.x + textGlyph.Position.x,
				position.y - textGlyph.Position.y
			);
			const glm::vec2 min(worldTopLeft.x, worldTopLeft.y - size.y);
			const glm::vec2 max(worldTopLeft.x + size.x, worldTopLeft.y);

			SubmitTextQuad(min, max, glyph.UVMin, glyph.UVMax, color, atlas);
		}
	}

	glm::vec2 Renderer2D::MeasureText(const Ref<Font>& font, const std::string& text, float scale)
	{
		if (!font)
			return glm::vec2(0.0f);

		return font->MeasureText(text, scale);
	}

	void Renderer2D::ResetStats()
	{
		if (!s_Data)
			return;

		s_Data->Stats = {};
	}

	const Renderer2D::Statistics& Renderer2D::GetStats()
	{
		static Statistics empty;
		return s_Data ? s_Data->Stats : empty;
	}

	void Renderer2D::DrawQuadInternal(
		const glm::mat4& transform,
		const Ref<Texture2D>& texture,
		const glm::vec4& tint,
		float tiling,
		const glm::vec2& uvMin,
		const glm::vec2& uvMax
	)
	{
		if (!s_Data)
			return;

		const Ref<Texture2D>& textureToUse = texture ? texture : s_Data->WhiteTexture;

		s_Data->QuadShader->Bind();
		s_Data->QuadShader->SetMat4("u_ViewProjection", glm::value_ptr(s_Data->ViewProjection));
		s_Data->QuadShader->SetMat4("u_Transform", glm::value_ptr(transform));
		s_Data->QuadShader->SetFloat4("u_Tint", tint.x, tint.y, tint.z, tint.w);
		s_Data->QuadShader->SetFloat("u_Tiling", tiling);
		s_Data->QuadShader->SetFloat2("u_UVMin", uvMin.x, uvMin.y);
		s_Data->QuadShader->SetFloat2("u_UVMax", uvMax.x, uvMax.y);
		s_Data->QuadShader->SetInt("u_Texture", 0);

		textureToUse->Bind(0);
		Renderer::Submit(s_Data->QuadShader, s_Data->QuadVertexArray);

		s_Data->Stats.DrawCalls++;
		s_Data->Stats.QuadCount++;
	}

	void Renderer2D::SubmitTextQuad(
		const glm::vec2& min,
		const glm::vec2& max,
		const glm::vec2& uvMin,
		const glm::vec2& uvMax,
		const glm::vec4& color,
		const Ref<Texture2D>& atlas
	)
	{
		if (!s_Data || !atlas)
			return;

		if (s_Data->TextAtlas && s_Data->TextAtlas != atlas)
			FlushText();

		if (s_Data->TextVertices.size() + 4 > MaxTextQuads * 4)
			FlushText();

		s_Data->TextAtlas = atlas;

		TextVertex v0;
		v0.Position = glm::vec3(min.x, min.y, 0.0f);
		v0.TexCoord = glm::vec2(uvMin.x, uvMin.y);
		v0.Color = color;

		TextVertex v1;
		v1.Position = glm::vec3(max.x, min.y, 0.0f);
		v1.TexCoord = glm::vec2(uvMax.x, uvMin.y);
		v1.Color = color;

		TextVertex v2;
		v2.Position = glm::vec3(max.x, max.y, 0.0f);
		v2.TexCoord = glm::vec2(uvMax.x, uvMax.y);
		v2.Color = color;

		TextVertex v3;
		v3.Position = glm::vec3(min.x, max.y, 0.0f);
		v3.TexCoord = glm::vec2(uvMin.x, uvMax.y);
		v3.Color = color;

		s_Data->TextVertices.push_back(v0);
		s_Data->TextVertices.push_back(v1);
		s_Data->TextVertices.push_back(v2);
		s_Data->TextVertices.push_back(v3);

		s_Data->TextQuadCount++;
		s_Data->Stats.QuadCount++;
	}

	void Renderer2D::FlushText()
	{
		if (!s_Data || s_Data->TextVertices.empty())
			return;

		s_Data->TextVertexBuffer->SetData(
			s_Data->TextVertices.data(),
			static_cast<uint32_t>(s_Data->TextVertices.size() * sizeof(TextVertex))
		);

		s_Data->TextShader->Bind();
		s_Data->TextShader->SetMat4("u_ViewProjection", glm::value_ptr(s_Data->ViewProjection));
		s_Data->TextShader->SetInt("u_Texture", 0);
		s_Data->TextAtlas->Bind(0);

		Renderer::Submit(
			s_Data->TextShader,
			s_Data->TextVertexArray,
			s_Data->TextQuadCount * 6
		);

		s_Data->Stats.DrawCalls++;
		s_Data->TextVertices.clear();
		s_Data->TextQuadCount = 0;
		s_Data->TextAtlas.reset();
	}
}
