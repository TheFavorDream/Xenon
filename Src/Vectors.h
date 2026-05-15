#pragma once

namespace Xenon
{


	template <typename Type>
	struct Vec2
	{
		Vec2(Type pVal = Type()) :
			X(pVal), Y(pVal)
		{}
		Vec2(Type pVals[2])
		{
			X = pVals[0];
			Y = pVals[1];

		}
		Vec2(Type pX, Type pY) :
			X(pX), Y(pY)
		{}

		union {
			Type X = Type();
			Type R;
		};

		union {
			Type Y = Type();
			Type G;
		};
	};



	template <typename Type>
	struct Vec3
	{
		Vec3(Type pVal = Type()) :
			X(pVal), Y(pVal), Z(pVal)
		{}
		Vec3(Type pVals[3])
		{
			X = pVals[0];
			Y = pVals[1];
			Z = pVals[2];

		}
		Vec3(Type pX, Type pY, Type pZ) :
			X(pX), Y(pY), Z(pZ)
		{}

		union {
			Type X = Type();
			Type R;
		};

		union {
			Type Y = Type();
			Type G;
		};

		union {
			Type Z = Type();
			Type B;
		};
	};


	template <typename Type>
	struct Vec4
	{
		Vec4(Type pVal = Type()) :
			X(pVal), Y(pVal), Z(pVal), W(pVal)
		{}
		Vec4(Type pVals[4]) {
			X = pVals[0];
			Y = pVals[1];
			Z = pVals[2];
			W = pVals[3];
		}
		Vec4(Type pX, Type pY, Type pZ, Type pW) :
			X(pX), Y(pY), Z(pZ), W(pW)
		{}

		union {
			Type X = Type();
			Type R;
		};

		union {
			Type Y = Type();
			Type G;
		};
		union {
			Type Z = Type();
			Type B;
		};
		union {
			Type W = Type();
		};
	};



	//Implementation of Xenon's matrix
	//Stored as Column Major
	struct Mat4
	{

		Mat4(float pValues[16])
		{
			memcpy(&Array[0], &pValues[0], sizeof(double) * 16);
		}

		//By Default Initializes a identity matrix
		Mat4()
		{
			for (uint16_t i = 0; i < 16; i++)
			{
				Array[i] = 0.0f;
			}
		}

	private:
		float Array[16];
	};




	//Implementation of Xenon's matrix

	struct Mat3
	{

		Mat3(float pVal = 1.0f) {} //By Default Initializes a identity matrix


	private:
		float Array[9];
	};


};